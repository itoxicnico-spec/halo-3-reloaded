#include "custom_helmet.h"

#include "data_crt.h"

extern "C" int PORT_MS_ABI port_config_custom_helmet(char *out, unsigned long capacity);
extern "C" unsigned int PORT_MS_ABI port_storage_data_read(const char *name, void *buffer, unsigned int capacity,
                                                           unsigned int *size);
extern "C" int PORT_MS_ABI port_config_custom_cosmetics(void);
extern "C" void PORT_MS_ABI port_write_error(const char *text);
extern "C" int port_storage_data_file(const char *name, char host_path[1024]);
extern "C" unsigned long port_host_list_directory(const char *path,
                                                  int (*visit)(void *context, const char *name, int is_directory),
                                                  void *context);

namespace {

// A skinned vertex (vertex buffer declaration 3) in host order.
struct s_skinned_vertex {
    uint16_t position[4]; // USHORT4N over the model's compression bounds
    uint16_t texcoord[2];
    uint32_t normal, tangent, binormal; // DHEN3N: X in bits 0..9, Y 10..20, Z 21..31
    uint32_t nodes, weights;            // UBYTE4, UBYTE4N: the first in the top byte
};
static_assert(sizeof(s_skinned_vertex) == 32, "skinned vertex size");

constexpr uint32_t k_header_size = 32, k_file_vertex_size = 36;
constexpr uint32_t k_shell_indices = 2472; // the retail helmet's first part; the visor's 31 indices follow
constexpr uint32_t k_large_max = 65535;    // version 2: 16-bit indices and vertex counts
constexpr uint32_t k_max_file = k_header_size + k_large_max * k_file_vertex_size + k_large_max * 2u;
constexpr uint32_t k_retail_strip_hash = 0xbc9e35d1u; // FNV-1a of the retail helmet's indices in host order
constexpr uint32_t k_head_node = 15;
constexpr uint32_t k_name_size = 64;

uint32_t hash_bytes(const uint8_t *data, uint32_t size)
{
    uint32_t hash = 2166136261u;
    for (uint32_t i = 0; i < size; i++) hash = (hash ^ data[i]) * 16777619u;
    return hash;
}

uint32_t le32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
uint16_t le16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }

// The chosen helmets' files (the setting's folders, in its order), each read and checked once: a version 2 file, a
// triangle list drawn from buffers of its own. s_state: 0 not yet, 1 reading, 2 done.
struct s_helmet {
    uint8_t file[k_max_file];
    uint32_t vertex_count, index_count;
    uint32_t visor_index_count;   // the last indices are the visor's, drawn with the retail visor's material
    float lighting_scale = 1.0f;  // brings the file's light transfer to the retail helmet's brightness
    char name[k_name_size];       // its folder
};
s_helmet s_helmets[k_custom_helmet_max];
int s_helmet_count;
int s_selected;               // the helmet the large_ functions give (the render thread's, port_custom_helmet_select)
uint16_t s_position_w;        // the retail helmet's unused fourth position component, kept on every vertex
uint16_t s_visor_texcoord[2]; // where the retail visor's vertices sit on its texture (their average)
int s_retail_seen;            // the retail helmet was found in a loaded resource
int s_state;

bool load_one(const char *folder, s_helmet *helmet)
{
    char name[192];
    if (!*folder) return false;
    for (const char *c = folder; *c; c++)
        if (*c == '/' || *c == '\\' || *c == ':' || (c[0] == '.' && c[1] == '.')) return false; // a folder name only
    static const char prefix[] = "custom_armor/", suffix[] = "/helmet.h3armor";
    uint32_t at = 0;
    for (const char *c = prefix; *c; c++) name[at++] = *c;
    for (const char *c = folder; *c && at < 150; c++) name[at++] = *c;
    for (const char *c = suffix; *c; c++) name[at++] = *c;
    name[at] = 0;
    uint8_t *file = helmet->file;
    unsigned int size = 0;
    if (port_storage_data_read(name, file, k_max_file, &size) != 0 || size < k_header_size) return false;
    // "H3AR", version 2, slot 0 (the Hayabusa helmet)
    if (le32(file) != 0x52413348u || le32(file + 4) != 2 || le32(file + 8) != 0) return false;
    const uint32_t vertices = le32(file + 12), indices = le32(file + 16);
    if (vertices < 3 || vertices > k_large_max || indices < 3 || indices > k_large_max - k_large_max % 3u ||
        indices % 3u != 0 || size != k_header_size + vertices * k_file_vertex_size + indices * 2u)
        return false;
    const uint8_t *list = file + k_header_size + vertices * k_file_vertex_size;
    for (uint32_t i = 0; i < indices; i++)
        if (le16(list + i * 2u) >= vertices) return false;
    const uint32_t visor = le32(file + 20);
    if (visor > indices - 3u || visor % 3u != 0) return false;
    helmet->visor_index_count = visor;
    helmet->vertex_count = vertices;
    helmet->index_count = indices;
    uint32_t n = 0;
    for (const char *c = folder; *c && n + 1 < k_name_size; c++) helmet->name[n++] = *c;
    helmet->name[n] = 0;
    return true;
}

// "all": the folders of data/custom_armor, in name order, as a comma list.
struct s_folder_scan {
    char names[32][k_name_size];
    int count;
};

int folder_visit(void *context, const char *name, int is_directory)
{
    s_folder_scan *scan = (s_folder_scan *)context;
    if (!is_directory || scan->count >= 32) return 1;
    uint32_t n = 0;
    while (name[n] && n + 1 < k_name_size) n++;
    if (name[n]) return 1; // too long for a helmet's name
    memcpy(scan->names[scan->count], name, n + 1);
    scan->count++;
    return 1;
}

bool name_before(const char *a, const char *b)
{
    for (;; a++, b++) {
        const char x = (char)(*a >= 'A' && *a <= 'Z' ? *a + 32 : *a), y = (char)(*b >= 'A' && *b <= 'Z' ? *b + 32 : *b);
        if (x != y) return x < y;
        if (!x) return false;
    }
}

void all_folders(char *out, uint32_t capacity)
{
    out[0] = 0;
    char path[1024];
    if (!port_storage_data_file("custom_armor/x", path)) return;
    uint32_t end = 0;
    while (path[end]) end++;
    while (end > 0 && path[end - 1] != '/' && path[end - 1] != '\\') end--;
    if (end == 0) return;
    path[end - 1] = 0; // the folder itself
    static s_folder_scan scan;
    scan.count = 0;
    port_host_list_directory(path, folder_visit, &scan);
    for (int i = 1; i < scan.count; i++) // insertion sort by name
        for (int j = i; j > 0 && name_before(scan.names[j], scan.names[j - 1]); j--) {
            char t[k_name_size];
            memcpy(t, scan.names[j], k_name_size);
            memcpy(scan.names[j], scan.names[j - 1], k_name_size);
            memcpy(scan.names[j - 1], t, k_name_size);
        }
    uint32_t at = 0;
    for (int i = 0; i < scan.count; i++) {
        uint32_t n = 0;
        while (scan.names[i][n]) n++;
        if (at + n + 2 > capacity) break;
        if (at) out[at++] = ',';
        memcpy(out + at, scan.names[i], n);
        at += n;
        out[at] = 0;
    }
}

// The setting: "all" (every folder of data/custom_armor), one folder, or several separated by commas
// ("ghost, skull_king"): each a helmet of its own. A folder without a valid helmet.h3armor is skipped.
void load_helmets(void)
{
    char value[1024];
    if (!port_config_custom_helmet(value, sizeof(value))) return;
    if ((value[0] == 'a' || value[0] == 'A') && (value[1] == 'l' || value[1] == 'L') &&
        (value[2] == 'l' || value[2] == 'L') && value[3] == 0)
        all_folders(value, sizeof(value));
    const char *c = value;
    while (*c && s_helmet_count < (int)k_custom_helmet_max) {
        char folder[k_name_size];
        uint32_t n = 0;
        while (*c == ' ' || *c == ',') c++;
        while (*c && *c != ',' && n + 1 < k_name_size) folder[n++] = *c++;
        while (n > 0 && folder[n - 1] == ' ') n--;
        folder[n] = 0;
        while (*c && *c != ',') c++;
        if (n && load_one(folder, &s_helmets[s_helmet_count])) s_helmet_count++;
    }
    // the log names them: "port: custom helmets: ghost, skull_king"
    char line[400];
    uint32_t at = 0;
    for (const char *t = "port: custom helmets:"; *t; t++) line[at++] = *t;
    for (int h = 0; h < s_helmet_count; h++) {
        if (h) line[at++] = ',';
        line[at++] = ' ';
        for (const char *t = s_helmets[h].name; *t && at < sizeof(line) - 8; t++) line[at++] = *t;
    }
    if (!s_helmet_count)
        for (const char *t = " none"; *t; t++) line[at++] = *t;
    line[at++] = '\n';
    line[at] = 0;
    port_write_error(line);
}

// DEC3N: three signed 10-bit components, the first in bits 0..9.
double dec3_first(uint32_t word) { return (double)((int32_t)(word << 22) >> 22) / 511.0; }

uint32_t dec3_scaled(uint32_t word, float scale)
{
    uint32_t out = word & 0xc0000000u;
    for (uint32_t k = 0; k < 3; k++) {
        const int32_t c = (int32_t)(word << (22 - 10 * k)) >> 22;
        float s = (float)c * scale;
        s = s < -511.0f ? -511.0f : s > 511.0f ? 511.0f : s;
        out |= ((uint32_t)(int32_t)(s < 0 ? s - 0.5f : s + 0.5f) & 0x3ffu) << (10 * k);
    }
    return out;
}

void write_vertex(const uint8_t *in, s_skinned_vertex *out)
{
    for (uint32_t axis = 0; axis < 3; axis++) out->position[axis] = le16(in + axis * 2u);
    out->texcoord[0] = le16(in + 6);
    out->texcoord[1] = le16(in + 8);
    out->normal = le32(in + 12);
    out->tangent = le32(in + 16);
    out->binormal = le32(in + 20);
    // Every vertex follows the head alone, so the helmet turns with it.
    out->nodes = k_head_node << 24;
    out->weights = 0xffu << 24;
}

const s_helmet *selected(void)
{
    if (!port_custom_helmet_shown() || !__atomic_load_n(&s_retail_seen, __ATOMIC_ACQUIRE)) return 0;
    return s_selected >= 0 && s_selected < s_helmet_count ? &s_helmets[s_selected] : 0;
}

} // namespace

int port_custom_helmet_enabled(void)
{
    if (__atomic_load_n(&s_state, __ATOMIC_ACQUIRE) != 2) {
        int expected = 0;
        if (__atomic_compare_exchange_n(&s_state, &expected, 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
            load_helmets();
            __atomic_store_n(&s_state, 2, __ATOMIC_RELEASE);
        }
        while (__atomic_load_n(&s_state, __ATOMIC_ACQUIRE) != 2) {
        }
    }
    return s_helmet_count != 0;
}

// Whether the extra helmets are offered and drawn now: loaded, and Custom Cosmetics on (live). Off, every extra helmet
// choice, the player's own and other players', is treated as no choice: the default helmet.
int port_custom_helmet_shown(void)
{
    return port_config_custom_cosmetics() && port_custom_helmet_enabled();
}

extern "C" int PORT_MS_ABI port_custom_helmet_available(void)
{
    return port_custom_helmet_shown();
}

extern "C" int PORT_MS_ABI port_custom_helmet_count(void)
{
    return port_custom_helmet_shown() ? s_helmet_count : 0;
}

extern "C" int PORT_MS_ABI port_custom_helmet_folder(int helmet, char *out, unsigned long capacity)
{
    if (!port_custom_helmet_shown() || helmet < 0 || helmet >= s_helmet_count || !out || capacity == 0) return 0;
    unsigned long n = 0;
    for (const char *c = s_helmets[helmet].name; *c && n + 1 < capacity; c++) out[n++] = *c;
    out[n] = 0;
    return 1;
}

extern "C" void PORT_MS_ABI port_custom_helmet_select(int helmet)
{
    s_selected = helmet;
}

// The retail helmet's mesh, as a resource page is converted (resource_swap.cpp): only measured, never changed (the
// extra helmets are drawn from buffers of their own, render_mesh.cpp).
int port_custom_helmet_write(uint8_t *vertex_data, uint8_t *lighting_data, uint8_t *index_data)
{
    if (!port_custom_helmet_enabled()) return 0;
    if (hash_bytes(index_data, k_custom_helmet_index_count * 2u) != k_retail_strip_hash) return 0;
    if (__atomic_load_n(&s_retail_seen, __ATOMIC_ACQUIRE)) return 1;
    s_position_w = le16(vertex_data + 6);
    // The retail shell's mean ambient light (the first PRT coefficient) and the retail visor's texture place.
    double retail = 0, u = 0, v = 0;
    uint32_t retail_n = 0, visor_n = 0;
    for (uint32_t i = 0; i < k_custom_helmet_index_count; i++) {
        const uint16_t index = le16(index_data + i * 2u);
        if (index >= k_custom_helmet_vertex_count) continue;
        if (i < k_shell_indices) {
            retail += dec3_first(le32(lighting_data + index * 12u));
            retail_n++;
        } else {
            u += le16(vertex_data + index * 32u + 8);
            v += le16(vertex_data + index * 32u + 10);
            visor_n++;
        }
    }
    if (visor_n) {
        s_visor_texcoord[0] = (uint16_t)(u / visor_n + 0.5);
        s_visor_texcoord[1] = (uint16_t)(v / visor_n + 0.5);
    }
    for (int h = 0; h < s_helmet_count; h++) {
        s_helmet &helmet = s_helmets[h];
        double ours = 0;
        uint32_t ours_n = 0;
        const uint8_t *in = helmet.file + k_header_size;
        for (uint32_t i = 0; i < helmet.vertex_count; i++, in += k_file_vertex_size)
            if (!le16(in + 10)) {
                ours += dec3_first(le32(in + 24));
                ours_n++;
            }
        if (retail_n && ours_n && ours > 0 && retail > 0) {
            const double scale = (retail / retail_n) / (ours / ours_n);
            helmet.lighting_scale = (float)(scale < 0.5 ? 0.5 : scale > 3.0 ? 3.0 : scale);
        }
    }
    __atomic_store_n(&s_retail_seen, 1, __ATOMIC_RELEASE);
    return 1;
}

extern "C" unsigned int PORT_MS_ABI port_custom_helmet_large_vertex_count(void)
{
    const s_helmet *helmet = selected();
    return helmet ? helmet->vertex_count : 0;
}

extern "C" unsigned int PORT_MS_ABI port_custom_helmet_large_index_count(void)
{
    const s_helmet *helmet = selected();
    return helmet ? helmet->index_count : 0;
}

extern "C" unsigned int PORT_MS_ABI port_custom_helmet_large_visor_index_count(void)
{
    const s_helmet *helmet = selected();
    return helmet ? helmet->visor_index_count : 0;
}

extern "C" int PORT_MS_ABI port_custom_helmet_large_fill(void *vertices, void *lighting, void *indices)
{
    const s_helmet *helmet = selected();
    if (!helmet || !vertices || !lighting || !indices) return 0;
    const uint8_t *in = helmet->file + k_header_size;
    uint8_t *vertex_data = (uint8_t *)vertices, *lighting_data = (uint8_t *)lighting;
    for (uint32_t v = 0; v < helmet->vertex_count; v++, in += k_file_vertex_size) {
        s_skinned_vertex out;
        out.position[3] = s_position_w;
        write_vertex(in, &out);
        const bool visor = le16(in + 10) != 0;
        if (visor) { // the visor material's texture: where the retail visor sits on it
            out.texcoord[0] = s_visor_texcoord[0];
            out.texcoord[1] = s_visor_texcoord[1];
        }
        memcpy(vertex_data + v * sizeof(out), &out, sizeof(out));
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t word = dec3_scaled(le32(in + 24 + k * 4u), visor ? 1.0f : helmet->lighting_scale);
            memcpy(lighting_data + v * 12u + k * 4u, &word, 4);
        }
    }
    memcpy(indices, helmet->file + k_header_size + helmet->vertex_count * k_file_vertex_size, helmet->index_count * 2u);
    return 1;
}
