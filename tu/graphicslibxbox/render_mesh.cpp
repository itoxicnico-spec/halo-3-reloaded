#include "geometry/geometry_definitions.h"
#include "rasterizer/rasterizer_state_globals.h"
// graphicslibxbox/render_mesh.obj: from the records 0x171020 0x174580 0x175810 0x175898 0x230668 0x459f78
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/tag_groups.h"
#include "effects/effect_array_globals.h"
#include "rasterizer/rasterizer_primitives.h"
#include "math/matrix_math_types.h"
#include "memory/data_types.h"
#include <xtl.h>
#include "rasterizer/rasterizer.h"
#include <string.h>
#include "render/render_mesh.h"
#include "render/render_lightmap_shadows_globals.h"
#include "rasterizer/xenon/rasterizer_xenon_submit.h"
#include "render_methods/render_method_submit.h"
#include "render_methods/render_method_submit_globals.h"
#include "render_methods/render_method_data.h"
#include "effects/decals.h"
#include "rasterizer/xenon/rasterizer_xenon_main_globals.h"
// @address 0x8368d0 g_player_render_tuning
// @address 0x8c46eb ?m_valid@c_render_method_data@@2_NA
// @address 0x16fd28 rasterizer_set_alpha_test_enabled
// @address 0x16f0a8 rasterizer_set_packed_blend_state
#include "cache/cache_files.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cache/geometry_storage.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "geometry/geometry_block_types.h"
#include "memory/datum_index.h"
#include "multithreading/thread_tls.h"
#include "scenario/scenario.h"
#include "rasterizer/rasterizer_geometry_types.h"
#include "rasterizer/rasterizer_vertex_buffer.h"
#include "models/model_skinning_matrix_types.h"
#include "render/render.h"
#include "render/render_objects.h"
#include "rasterizer/rasterizer_vertex_types.h"
#include "render_methods/render_method.h"
#include "math/real_math_types.h"
#include "render_methods/render_method_definitions.h"
#include "tag_files/tag_types.h"
#include "render/shader_extern_info_types.h"

// @address 0x81dc00 g_last_skinning_matrix_address
const s_model_skinning_matrix *g_last_skinning_matrix_address;


// @address 0x81dacc g_last_skinning_matrix_count


#include "geometry/render_geometry_mesh_types.h"
#include "geometry/render_geometry_parts.h"


#include "geometry/render_geometry_types.h"
#include "geometry/geometry_material_types.h"

#include "cutscene/cinematic_globals_types.h"
#include "game/players_globals.h"


#include "effects/decal_definition_types.h"

#include "effects/decal_system_types.h"
#include "memory/data.h"

#include "effects/decal_types.h"

void real_matrix4x3_to_s_model_skinning_matrix(s_model_skinning_matrix *skinning, const real_matrix4x3 *matrix)
{
    skinning->rows[0][0] = matrix->scale * matrix->rotation.forward.i;
    skinning->rows[0][1] = matrix->scale * matrix->rotation.left.i;
    skinning->rows[0][2] = matrix->scale * matrix->rotation.up.i;
    skinning->rows[0][3] = matrix->position.x;
    skinning->rows[1][0] = matrix->scale * matrix->rotation.forward.j;
    skinning->rows[1][1] = matrix->scale * matrix->rotation.left.j;
    skinning->rows[1][2] = matrix->scale * matrix->rotation.up.j;
    skinning->rows[1][3] = matrix->position.y;
    skinning->rows[2][0] = matrix->scale * matrix->rotation.forward.k;
    skinning->rows[2][1] = matrix->scale * matrix->rotation.left.k;
    skinning->rows[2][2] = matrix->scale * matrix->rotation.up.k;
    skinning->rows[2][3] = matrix->position.z;
}

// @address 0x175810 ?render_mesh_submit_rigid_matrix@@YAXPBUreal_matrix4x3@@@Z
void render_mesh_submit_rigid_matrix(struct real_matrix4x3 const * matrix)
{
    s_model_skinning_matrix constants;
    real_matrix4x3_to_s_model_skinning_matrix(&constants, matrix);
    if (c_render_globals::get_skinning_constants_owned()) {
        D3DVECTOR4 *destination;
        c_rasterizer::get_device()->GpuBeginVertexShaderConstantF4(16, &destination, 4);
        memcpy(destination, &constants, sizeof(constants));
    } else {
        c_rasterizer::get_device()->SetVertexShaderConstantF(16, constants.rows[0], 3);
    }
}



void render_mesh_submit_skinning(const s_model_skinning_matrix *matrices, long matrix_count)
{
    if (c_render_globals::get_skinning_constants_owned()) {
        D3DVECTOR4 *constants;
        c_rasterizer::get_device()->GpuBeginVertexShaderConstantF4(16, &constants, ((matrix_count + 1) * 3) & ~3);
        memcpy(constants, matrices, matrix_count * 3 * sizeof(real_vector4d));
    } else {
        ::c_rasterizer::set_vertex_shader_constant(16, matrix_count * 3, (real_vector4d const *)(const float *)matrices);
    }
    g_last_skinning_matrix_address = matrices;
    g_last_skinning_matrix_count = matrix_count;
}

// @address 0x4aee0 k_mesh_part_type_entry_points
// @rdata 0x8204aee0..0x8204aef0
const long k_mesh_part_type_entry_points[] = {
    _entry_point_static_sh, _entry_point_static_prt_ambient, _entry_point_static_prt_linear, _entry_point_static_prt_quadratic};
// @rdata-end

namespace {
__forceinline bool render_mesh_game_paused()
{
    bool paused = false;
    if (cinematic_globals)
        paused = cinematic_globals->in_progress;
    return paused;
}
}


#if !defined(_XBOX) || defined(__clang__)
#include "render/render_custom_helmet.h"
#include "interface/modern_armory_setting.h"

extern "C" { bool g_custom_helmet_drawing = false; long g_custom_helmet_index = -1; long g_custom_helmet_material = -1; }
extern "C" void port_write_error(const char *text);
extern "C" char *getenv(const char *name); // the host C library's
#include "cseries/cseries.h"

namespace {
// The Spartan render model's resource (82 vertex and 41 index buffers) and its Hayabusa helmet mesh (port/data/custom_helmet.h).
enum {
    k_custom_helmet_model_vertex_buffers = 82,
    k_custom_helmet_model_index_buffers = 41,
    k_custom_helmet_vertex_buffer = 66,
    k_custom_helmet_lighting_buffer = 67,
    k_custom_helmet_index_buffer = 33,
};

struct s_custom_helmet_buffers {
    int state; // 0: not made yet, 1: ready, -1: failed
    c_rasterizer_vertex_buffer vertices;
    c_rasterizer_vertex_buffer lighting;
    c_rasterizer_index_buffer indices;
    long index_count;
    long visor_index_count;
};
const long k_custom_helmet_slots = 20; // extra helmets at most (port/data/custom_helmet.h k_custom_helmet_max)
s_custom_helmet_buffers g_custom_helmet_buffers[k_custom_helmet_slots]; // one for each extra helmet

// The extra helmet being drawn (render_objects.cpp), for the port's large_ functions; false when there is none.
bool custom_helmet_select(void)
{
    if (g_custom_helmet_index < 0 || g_custom_helmet_index >= k_custom_helmet_slots)
        return false;
    port_custom_helmet_select((int)g_custom_helmet_index);
    return true;
}

bool custom_helmet_layout(const s_geometry_block *block, const s_mesh *mesh)
{
    return block && block->vertex_buffer_count == k_custom_helmet_model_vertex_buffers &&
        block->index_buffer_count == k_custom_helmet_model_index_buffers &&
        (unsigned short)mesh->vertex_buffer_indices[0] == k_custom_helmet_vertex_buffer &&
        (unsigned short)mesh->index_buffer_indices[0] == k_custom_helmet_index_buffer;
}

// Only while the extra helmet is drawn (render_objects.cpp): the Hayabusa helmet itself stays as it is.
bool custom_helmet_mesh(const s_geometry_block *block, const s_mesh *mesh)
{
    return g_custom_helmet_drawing && block && block->vertex_buffer_count == k_custom_helmet_model_vertex_buffers &&
        block->index_buffer_count == k_custom_helmet_model_index_buffers &&
        (unsigned short)mesh->vertex_buffer_indices[0] == k_custom_helmet_vertex_buffer &&
        (unsigned short)mesh->index_buffer_indices[0] == k_custom_helmet_index_buffer &&
        custom_helmet_select() && port_custom_helmet_large_vertex_count() != 0;
}

// The large helmet's buffers, made on first use (the render thread) in the retail helmet's vertex formats.
const s_custom_helmet_buffers *custom_helmet_buffers(const s_geometry_block *block)
{
    s_custom_helmet_buffers &b = g_custom_helmet_buffers[g_custom_helmet_index];
    if (b.state)
        return b.state > 0 ? &b : 0;
    b.state = -1;
    const c_rasterizer_vertex_buffer *retail_vertices = block->vertex_entries[k_custom_helmet_vertex_buffer].vertex_buffer;
    const c_rasterizer_vertex_buffer *retail_lighting = block->vertex_entries[k_custom_helmet_lighting_buffer].vertex_buffer;
    const long vertex_count = (long)port_custom_helmet_large_vertex_count();
    const long index_count = (long)port_custom_helmet_large_index_count();
    if (!retail_vertices || !retail_lighting || retail_vertices->get_vertex_stride() != 32 ||
        retail_lighting->get_vertex_stride() != 12 || vertex_count <= 0 || index_count <= 0)
        return 0;
    if (!b.vertices.create(retail_vertices->get_declaration(), vertex_count) || !b.vertices.get_d3d_buffer() ||
        b.vertices.get_vertex_stride() != 32 ||
        !b.lighting.create(retail_lighting->get_declaration(), vertex_count) || !b.lighting.get_d3d_buffer() ||
        b.lighting.get_vertex_stride() != 12 ||
        !b.indices.create(c_rasterizer_index_buffer::_primitive_type_triangle_list, index_count) || !b.indices.get_d3d_buffer())
        return 0;
    void *vertices = c_rasterizer_vertex_buffer_factory_interface::write_lock(&b.vertices);
    void *lighting = c_rasterizer_vertex_buffer_factory_interface::write_lock(&b.lighting);
    void *indices = D3DIndexBuffer_Lock(b.indices.get_d3d_buffer(), 0, 0, 0);
    const int filled = port_custom_helmet_large_fill(vertices, lighting, indices);
    // Study aid (HALO3_HELMET_REPORT=1): the light transfer of the retail Hayabusa helmet and of the extra helmet, the
    // average of each of the nine coefficients, to compare their scale.
    if (const char *report = getenv("HALO3_HELMET_REPORT")) {
        if (report[0] == '1') {
            c_rasterizer_vertex_buffer *retail = const_cast<c_rasterizer_vertex_buffer *>(retail_lighting);
            c_rasterizer_vertex_buffer *retail_shape = const_cast<c_rasterizer_vertex_buffer *>(retail_vertices);
            const long retail_count = (long)(retail->get_vertex_count());
            const void *retail_data = c_rasterizer_vertex_buffer_factory_interface::write_lock(retail);
            const void *retail_shape_data = c_rasterizer_vertex_buffer_factory_interface::write_lock(retail_shape);
            const struct { const char *name; const void *data; const void *shape; long count; } sets[2] = {
                { "hayabusa", retail_data, retail_shape_data, retail_count }, { "extra", lighting, vertices, vertex_count } };
            for (int s = 0; s < 2; s++) {
                if (!sets[s].data || !sets[s].shape)
                    continue;
                // the nine coefficients' averages, then each first-order coefficient times each normal component
                // (which coefficient follows which direction, and with which sign)
                double sum[9] = { 0 }, cross[3][3] = { { 0 } };
                const unsigned int *words = (const unsigned int *)sets[s].data;
                for (long v = 0; v < sets[s].count; v++) {
                    double coefficient[9];
                    for (int w = 0; w < 3; w++) {
                        const unsigned int word = words[v * 3 + w];
                        for (int c = 0; c < 3; c++) {
                            int q = (int)((word >> (10 * c)) & 0x3ff);
                            if (q & 0x200)
                                q -= 0x400;
                            coefficient[w * 3 + c] = q / 511.0;
                            sum[w * 3 + c] += q / 511.0;
                        }
                    }
                    unsigned int packed;
                    memcpy(&packed, (const unsigned char *)sets[s].shape + v * 32 + 12, 4);
                    const int nx = (int)(packed << 22) >> 22, ny = (int)(packed << 11) >> 21, nz = (int)packed >> 21;
                    const double normal[3] = { nx / 511.0, ny / 1023.0, nz / 1023.0 };
                    for (int c = 0; c < 3; c++)
                        for (int k = 0; k < 3; k++)
                            cross[c][k] += coefficient[1 + c] * normal[k];
                }
                const double n = (double)sets[s].count;
                char text[256];
                csnzprintf(text, sizeof(text), "helmet prt %s (%ld vertices): %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f\n",
                    sets[s].name, sets[s].count, sum[0] / n, sum[1] / n, sum[2] / n,
                    sum[3] / n, sum[4] / n, sum[5] / n, sum[6] / n, sum[7] / n, sum[8] / n);
                port_write_error(text);
                csnzprintf(text, sizeof(text), "helmet prt %s c1*(nx ny nz) %.3f %.3f %.3f | c2* %.3f %.3f %.3f | c3* %.3f %.3f %.3f\n",
                    sets[s].name, cross[0][0] / n, cross[0][1] / n, cross[0][2] / n, cross[1][0] / n, cross[1][1] / n,
                    cross[1][2] / n, cross[2][0] / n, cross[2][1] / n, cross[2][2] / n);
                port_write_error(text);
            }
            if (retail_data)
                c_rasterizer_vertex_buffer_factory_interface::unlock(retail);
            if (retail_shape_data)
                c_rasterizer_vertex_buffer_factory_interface::unlock(retail_shape);
        }
    }
    c_rasterizer_vertex_buffer_factory_interface::unlock(&b.vertices);
    c_rasterizer_vertex_buffer_factory_interface::unlock(&b.lighting);
    c_rasterizer_index_buffer_factory_interface::unlock(&b.indices);
    if (!filled)
        return 0;
    b.index_count = index_count;
    b.visor_index_count = (long)port_custom_helmet_large_visor_index_count();
    b.state = 1;
    return &b;
}

} // namespace
#include "bitmaps/bitmap_group_definitions.h"
#include "bitmaps/bitmap_data.h"
namespace {
// Study aid: HALO3_HELMET_REPORT=1 writes, once per part, what the retail Hayabusa helmet mesh draws with
// (its shader tag, options, textures and constants) to stderr.
void custom_helmet_report(const s_geometry_block *block, const s_mesh *mesh, const s_part *part,
    const geometry_material *materials, int mode, int kind)
{
    static int s_enabled = -1;
    static int s_done[4];
    if (s_enabled < 0) {
        const char *value = getenv("HALO3_HELMET_REPORT");
        s_enabled = value && value[0] == '1';
    }
    if (!s_enabled || !block || block->vertex_buffer_count != k_custom_helmet_model_vertex_buffers ||
        block->index_buffer_count != k_custom_helmet_model_index_buffers ||
        (unsigned short)mesh->vertex_buffer_indices[0] != k_custom_helmet_vertex_buffer ||
        (unsigned short)mesh->index_buffer_indices[0] != k_custom_helmet_index_buffer)
        return;
    const int slot = part->index_start == 0 ? 0 : 1;
    if (s_done[slot]++)
        return;
    char text[256];
    csnzprintf(text, sizeof(text),
        "helmet: part %d material %d indices %u+%u vertices %u type %u specialized %u subparts %d | mesh flags %u vertex_type %u prt %u"
        " index_type %u vb %d %d %d %d | entry %d kind %d\n",
        slot, part->material_index, part->index_start, part->index_count, part->vertex_count, part->type,
        part->specialized_render, part->subpart_count, mesh->flags, mesh->vertex_type, mesh->prt_type, mesh->index_buffer_type,
        mesh->vertex_buffer_indices[0], mesh->vertex_buffer_indices[1], mesh->vertex_buffer_indices[2],
        mesh->vertex_buffer_indices[3], mode, kind);
    port_write_error(text);
    const long tag_index = materials[part->material_index].render_method.index;
    const c_render_method *method = TAG_GET('rm  ', c_render_method, tag_index);
    if (!method)
        return;
    csnzprintf(text, sizeof(text), "helmet:  shader tag %ld (absolute %ld) definition %ld flags %u sort %u options %ld:",
        tag_index, (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(tag_index), (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(method->definition.index),
        method->flags, method->sort_layer, method->options.count);
    port_write_error(text);
    for (long i = 0; i < method->options.count && i < 24; i++) {
        csnzprintf(text, sizeof(text), " %ld", method->get_selected_option((short)i));
        port_write_error(text);
    }
    port_write_error("\n");
    const s_render_method_postprocess_definition *post = method->get_postprocess_definition();
    if (!post)
        return;
    csnzprintf(text, sizeof(text), "helmet:  template %ld textures %ld constants %ld integers %ld booleans 0x%lx blend %ld flags 0x%lx\n",
        (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(post->template_reference.index), post->textures.count, post->real_constants.count(),
        post->integer_values.count, post->boolean_values, post->alpha_blend_mode, (unsigned long)post->flags);
    port_write_error(text);
    const s_render_method_texture *textures = (const s_render_method_texture *)post->textures.address;
    for (long i = 0; i < post->textures.count && i < 16; i++) {
        const s_render_method_texture &t = textures[i];
        const long bitmap = (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(t.bitmap.index);
        csnzprintf(text, sizeof(text), "helmet:  texture %ld bitmap %ld index %u address %u filter %u type %u transform %u",
            i, t.bitmap.index == -1 ? -1L : bitmap, t.index, t.address_mode, t.filter_mode, t.type, t.transform);
        port_write_error(text);
        const bitmap_group *group = t.bitmap.index == -1 ? 0 : TAG_GET('bitm', const bitmap_group, t.bitmap.index);
        if (group) {
            const s_tag_block &images = group->bitmaps.count ? group->bitmaps : group->xenon_bitmaps;
            csnzprintf(text, sizeof(text), " | usage %ld bitmaps %ld xenon %ld", group->usage, group->bitmaps.count, group->xenon_bitmaps.count);
            port_write_error(text);
            if (images.count > 0) {
                const bitmap_data *image = (const bitmap_data *)images.address;
                csnzprintf(text, sizeof(text), " first %dx%d format %d type %d mips %d curve %u flags 0x%x",
                    image->width, image->height, image->format, image->type, image->mipmap_count, image->curve, image->flags);
                port_write_error(text);
            }
        }
        port_write_error("\n");
    }
    const real_vector4d *constants = post->real_constants.begin();
    for (long i = 0; i < post->real_constants.count() && i < 48; i++) {
        csnzprintf(text, sizeof(text), "helmet:  constant %ld %.4f %.4f %.4f %.4f\n", i, constants[i].i, constants[i].j,
            constants[i].k, constants[i].l);
        port_write_error(text);
    }
    csnzprintf(text, sizeof(text), "helmet:  change colors %08lx %08lx %08lx %08lx\n", c_render_method_data::m_change_colors[0],
        c_render_method_data::m_change_colors[1], c_render_method_data::m_change_colors[2], c_render_method_data::m_change_colors[3]);
    port_write_error(text);
}

const s_geometry_block *render_mesh_geometry_block(const s_render_geometry *geometry)
{
    const c_tag_resource_cache_file_access_cache *cache =
        g_geometry_globals.manager->m_resource_cache.m_geometry_storage.m_per_thread_access_cache[get_current_thread_index()];
    return static_cast<const s_geometry_block *>(cache->m_resource_values[datum_index_to_absolute_index(geometry->api_resource_handle)]);
}
} // namespace

namespace {
// Spartan visor materials, found by their constants: 2 the base colour, 6 the dark tint, 7 the highlight. The
// Hayabusa visor's (its own gold) is known; others count when they share its template and have a gold of their own.
struct s_visor_material
{
    long tag_index;
    real_vector4d original[3];
};
const long k_visor_slots[3] = { 2, 6, 7 };
unsigned char g_visor_kind[65536]; // by absolute tag index: 0 not looked at, 1 a visor, 2 not
s_visor_material g_visors[64];
long g_visor_count;
long g_visor_template = -1;
long g_visor_applied = 0; // the colour the visors have now (0 their own)

bool visor_near(const real_vector4d &v, float r, float g, float b)
{
    const float e = 0.01f;
    return v.i > r - e && v.i < r + e && v.j > g - e && v.j < g + e && v.k > b - e && v.k < b + e;
}

s_visor_material *visor_material(long tag_index)
{
    const long absolute = (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(tag_index);
    if (tag_index == -1 || absolute < 0 || absolute >= (long)NUMBEROF(g_visor_kind))
        return 0;
    if (g_visor_kind[absolute] == 0)
    {
        g_visor_kind[absolute] = 2;
        const c_render_method *method = TAG_GET('rm  ', c_render_method, tag_index);
        const s_render_method_postprocess_definition *post = method ? method->get_postprocess_definition() : 0;
        if (post && post->real_constants.count() >= 8 && g_visor_count < (long)NUMBEROF(g_visors))
        {
            const real_vector4d *c = post->real_constants.begin();
            const long template_index = (long)DATUM_INDEX_TO_ABSOLUTE_INDEX(post->template_reference.index);
            const bool hayabusa = visor_near(c[2], 0.7686f, 0.4706f, 0.2235f) && visor_near(c[6], 0.5765f, 0.2980f, 0.0667f);
            const bool gold = c[2].i > 0.45f && c[2].i > c[2].j && c[2].j > c[2].k && c[2].k < 0.4f && c[7].i > 0.85f;
            // every Spartan visor (Mark VI's too, whose base is white over its gold texture) has the Hayabusa's dark tint
            const bool tint = visor_near(c[6], 0.5765f, 0.2980f, 0.0667f) && c[7].i > 0.85f;
            if (hayabusa)
                g_visor_template = template_index;
            if (hayabusa || tint || (gold && template_index == g_visor_template))
            {
                port_config_visor_unprotect(const_cast<real_vector4d *>(c), (unsigned long)(8 * sizeof(real_vector4d)));
                s_visor_material &visor = g_visors[g_visor_count++];
                visor.tag_index = tag_index;
                for (long i = 0; i < 3; i++)
                    visor.original[i] = c[k_visor_slots[i]];
                g_visor_kind[absolute] = 1;
            }
        }
    }
    if (g_visor_kind[absolute] != 1)
        return 0;
    for (long i = 0; i < g_visor_count; i++)
        if (g_visors[i].tag_index == tag_index)
            return &g_visors[i];
    return 0;
}

// Writes a visor's three colours: its own, or the chosen one's base, a darker and more saturated tint of it (as the
// gold's is of the gold) and a highlight near white.
void visor_write(const s_visor_material &visor, long color)
{
    const c_render_method *method = TAG_GET('rm  ', c_render_method, visor.tag_index);
    const s_render_method_postprocess_definition *post = method ? method->get_postprocess_definition() : 0;
    if (!post)
        return;
    real_vector4d *c = const_cast<real_vector4d *>(post->real_constants.begin());
    if (color == 0)
    {
        for (long i = 0; i < 3; i++)
            c[k_visor_slots[i]] = visor.original[i];
        return;
    }
    const float *rgb = k_visor_color_rgb[color];
    const float top = MAX(MAX(rgb[0], rgb[1]), MAX(rgb[2], 0.05f));
    real_vector4d base, tint, highlight;
    base.i = rgb[0]; base.j = rgb[1]; base.k = rgb[2]; base.l = visor.original[0].l;
    tint.i = rgb[0] * rgb[0] / top * 0.9f; tint.j = rgb[1] * rgb[1] / top * 0.9f; tint.k = rgb[2] * rgb[2] / top * 0.9f;
    tint.l = visor.original[1].l;
    highlight.i = 1.0f - (1.0f - rgb[0]) * 0.3f; highlight.j = 1.0f - (1.0f - rgb[1]) * 0.3f;
    highlight.k = 1.0f - (1.0f - rgb[2]) * 0.3f; highlight.l = visor.original[2].l;
    c[k_visor_slots[0]] = base;
    c[k_visor_slots[1]] = tint;
    c[k_visor_slots[2]] = highlight;
}
} // namespace

extern "C" bool render_mesh_visor_color_prepare(const s_part *part, const geometry_material *materials)
{
    // The visor colour: chosen in Settings > Appearance > Colors with Custom Cosmetics on; off, every visor keeps (or
    // gets back) its own gold.
    if (!part || !materials)
        return false;
    static long s_color = 0, s_calls = 0;
    if ((s_calls++ & 255) == 0) // the settings, now and then: they take the settings' lock
        s_color = custom_cosmetics_enabled() ? modern_armory_visor_color() : 0;
    if (s_color == 0 && g_visor_applied == 0)
        return false; // gold, as Halo 3 draws it: nothing changed
    const long color = s_color;
    if (color != g_visor_applied)
    {
        // a new choice: every visor found so far takes it (or its own gold back)
        for (long i = 0; i < g_visor_count; i++)
            visor_write(g_visors[i], color);
        g_visor_applied = color;
    }
    s_visor_material *visor = visor_material(materials[part->material_index].render_method.index);
    if (!visor)
        return false;
    if (color != 0)
        visor_write(*visor, color); // a visor found just now (gold: its own constants, untouched)
    return color != 0;
}

extern "C" bool render_mesh_part_uses_custom_helmet(const s_render_geometry *geometry, const s_mesh *mesh)
{
    return custom_helmet_mesh(render_mesh_geometry_block(geometry), mesh);
}

extern "C" long render_mesh_custom_helmet_mesh_index(const s_render_geometry *geometry)
{
    if (!custom_helmet_select() || !port_custom_helmet_large_vertex_count())
        return -1;
    const s_geometry_block *block = render_mesh_geometry_block(geometry);
    if (!block || block->vertex_buffer_count != k_custom_helmet_model_vertex_buffers ||
        block->index_buffer_count != k_custom_helmet_model_index_buffers)
        return -1;
    const s_mesh *meshes = (const s_mesh *)geometry->meshes.address;
    for (long i = 0; i < geometry->meshes.count; i++)
        if (custom_helmet_layout(block, &meshes[i]) && meshes[i].parts.count > 0)
            return i;
    return -1;
}

#include "rasterizer/rasterizer_textures_cache.h"
// D3DTexture_GetSurfaceLevel, D3DResource_Release and the D3DX picture loading: <xtl.h>'s
#include <stdlib.h>
extern "C" unsigned int port_storage_data_read(const char *name, void *buffer, unsigned int capacity, unsigned int *size);

namespace {
// The extra helmet's textures (data/custom_armor/<folder>/), in place of its borrowed material's: by the material's
// texture slot, the colour (helmet_color.png) for the base map, neutral ones for the detail, the colour change mask
// (none of the player's colour) and the two bump maps (flat).
const char *const k_custom_helmet_texture_files[] = {
    "helmet_color.png", "helmet_detail.png", "helmet_mask.png", "helmet_flat_normal.png", "helmet_flat_normal.png" };
const long k_custom_helmet_texture_count = NUMBEROF(k_custom_helmet_texture_files);
long g_custom_helmet_texture_state[k_custom_helmet_slots][k_custom_helmet_texture_count]; // per extra helmet: 0 not tried, 1 loaded, -1 none
c_rasterizer_texture_ref g_custom_helmet_textures[k_custom_helmet_slots][k_custom_helmet_texture_count];

// A picture from the folder (at most 1024 a side), sampled with the sRGB curve as the retail base maps are (their
// curve 1); the bump maps without.
bool custom_helmet_texture_load(long helmet, long slot)
{
    char folder[128], name[256];
    if (!port_custom_helmet_folder((int)helmet, folder, sizeof(folder)))
        return false;
    csnzprintf(name, sizeof(name), "custom_armor/%s/%s", folder, k_custom_helmet_texture_files[slot]);
    const unsigned int k_capacity = 24u << 20;
    void *file = malloc(k_capacity);
    unsigned int size = 0;
    bool loaded = false;
    if (file && port_storage_data_read(name, file, k_capacity, &size) == 0 && size > 0)
    {
        D3DXIMAGE_INFO info;
        if (D3DXGetImageInfoFromFileInMemory(file, size, &info) >= 0 && info.Width > 0 && info.Height > 0 &&
            info.Width <= 4096 && info.Height <= 4096)
        {
            long width = (long)info.Width, height = (long)info.Height;
            while (width > 1024 || height > 1024) // enough for a helmet, and a quarter of the memory
            {
                width = width > 1 ? width / 2 : 1;
                height = height > 1 ? height / 2 : 1;
            }
            // One level, as the armory background: lower levels written here through their surfaces read as black.
            const long levels = 1;
            // Loaded as plain 8_8_8_8 (what the decoder writes), then, for the colour maps, read through the sRGB curve:
            // the gamma sign on X, Y and Z, as gui_custom_bitmap_storage_xenon.cpp gives its pictures after loading.
            const bool srgb = slot < 3;
            const unsigned long format = c_rasterizer::bitmap_format_to_hardware_format(11, true, false, false);
            g_custom_helmet_textures[helmet][slot] = c_rasterizer_texture_ref::allocate(width, height, levels, (long)format, 0, false,
                (e_bitmap_type)0, false, 0);
            D3DTexture *d3d_texture = (D3DTexture *)g_custom_helmet_textures[helmet][slot].get_d3d_texture();
            if (d3d_texture)
            {
                loaded = true;
                for (long level = 0; level < levels && loaded; level++)
                {
                    D3DSurface *surface = D3DTexture_GetSurfaceLevel(d3d_texture, (UINT)level);
                    const long result = surface ? (long)D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, file, size, 0, (DWORD)-1, 0, &info) : -1;
                    loaded = result >= 0;
                    if (surface)
                        D3DResource_Release((D3DResource *)surface);
                    if (!loaded)
                    {
                        csnzprintf(name, sizeof(name), "custom helmet: %s level %ld of %ld (%ldx%ld): %s %lx\n",
                            k_custom_helmet_texture_files[slot], level, levels, width, height, surface ? "load" : "no surface",
                            (unsigned long)result);
                        port_write_error(name);
                    }
                }
                if (loaded && srgb)
                {
                    d3d_texture->Format.SignX = 3;
                    d3d_texture->Format.SignY = 3;
                    d3d_texture->Format.SignZ = 3;
                }
            }
            else
            {
                csnzprintf(name, sizeof(name), "custom helmet: no texture for %s (%ldx%ld, %ld levels, format %lx)\n",
                    k_custom_helmet_texture_files[slot], width, height, levels, format);
                port_write_error(name);
            }
        }
    }
    free(file);
    if (!loaded)
    {
        csnzprintf(name, sizeof(name), "custom helmet: no %s in data/custom_armor/%s\n", k_custom_helmet_texture_files[slot], folder);
        port_write_error(name);
    }
    return loaded;
}
} // namespace

extern "C" bool render_mesh_custom_helmet_texture(long bitmap_group_index, c_rasterizer_texture_ref *texture)
{
    if (!g_custom_helmet_drawing || bitmap_group_index == -1 || g_custom_helmet_material == -1 ||
        g_custom_helmet_index < 0 || g_custom_helmet_index >= k_custom_helmet_slots)
        return false;
    const long helmet = g_custom_helmet_index;
    const c_render_method *method = TAG_GET('rm  ', c_render_method, g_custom_helmet_material);
    const s_render_method_postprocess_definition *post = method ? method->get_postprocess_definition() : 0;
    if (!post)
        return false;
    const s_render_method_texture *textures = (const s_render_method_texture *)post->textures.address;
    for (long slot = 0; slot < post->textures.count && slot < k_custom_helmet_texture_count; slot++)
    {
        if (textures[slot].bitmap.index != bitmap_group_index)
            continue;
        if (g_custom_helmet_texture_state[helmet][slot] == 0)
            g_custom_helmet_texture_state[helmet][slot] = custom_helmet_texture_load(helmet, slot) ? 1 : -1;
        if (g_custom_helmet_texture_state[helmet][slot] != 1)
            return false;
        *texture = g_custom_helmet_textures[helmet][slot];
        return true;
    }
    return false;
}
#endif

// @address 0x174580 render_mesh_part
extern "C" void render_mesh_part(const s_render_geometry *geometry,
        const s_mesh *mesh,
        const s_part *part,
        int mode,
        const unsigned long *selection,
        const geometry_material *materials)
{
    const c_tag_resource_cache_file_access_cache *cache =
        g_geometry_globals.manager->m_resource_cache.m_geometry_storage.m_per_thread_access_cache[get_current_thread_index()];
    const s_geometry_block *block = static_cast<const s_geometry_block *>(
        cache->m_resource_values[datum_index_to_absolute_index(geometry->api_resource_handle)]);
    const c_rasterizer_index_buffer *buffer = block->entries[(unsigned short)mesh->index_buffer_indices[0]].index_buffer;
    const c_rasterizer_vertex_buffer *resource = block->vertex_entries[(unsigned short)mesh->vertex_buffer_indices[0]].vertex_buffer;
#if !defined(_XBOX) || defined(__clang__)
    const s_custom_helmet_buffers *custom_helmet = custom_helmet_mesh(block, mesh) ? custom_helmet_buffers(block) : 0;
    if (custom_helmet) {
        if (part->index_start != 0 && custom_helmet->visor_index_count == 0)
            return; // the retail visor, and the custom helmet has none
        buffer = &custom_helmet->indices;
        resource = &custom_helmet->vertices;
    }
#endif
    c_rasterizer::set_vertex_stream(resource);
    unsigned int index = (unsigned short)mesh->vertex_buffer_indices[2];
    if (index != 0xffff || (index = (unsigned short)mesh->vertex_buffer_indices[1]) != 0xffff) {
        const c_rasterizer_vertex_buffer *other = block->vertex_entries[index].vertex_buffer;
#if !defined(_XBOX) || defined(__clang__)
        if (custom_helmet && index == k_custom_helmet_lighting_buffer)
            other = &custom_helmet->lighting;
#endif
        if (other)
            c_rasterizer::set_vertex_stream(other);
    }
    if ((unsigned short)mesh->vertex_buffer_indices[3] != 0xffff) {
        const c_rasterizer_vertex_buffer *extra = block->vertex_entries[(unsigned short)mesh->vertex_buffer_indices[3]].vertex_buffer;
#if !defined(_XBOX) || defined(__clang__)
        // the helmet's light transfer (PRT) is this stream: the retail one has only the retail helmet's vertices
        if (custom_helmet && (unsigned short)mesh->vertex_buffer_indices[3] == k_custom_helmet_lighting_buffer)
            extra = &custom_helmet->lighting;
#endif
        c_rasterizer::set_vertex_stream(extra);
    }
    int kind = mesh->prt_type;
    if (mode == _entry_point_static_prt_quadratic) {
        if (mesh->flags & 1) {
            mode = _entry_point_static_per_vertex_color;
        } else {
            bool fast = false;
            if (!render_mesh_game_paused() && !((s_players_globals *)tls_players_globals())->suppressed)
                fast = ((g_player_render_tuning.flags >> 1) & 1) != 0;
            if (!fast)
                mode = k_mesh_part_type_entry_points[kind];
            else
                mode = _entry_point_static_sh;
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    custom_helmet_report(block, mesh, part, materials, mode, kind);
#endif
    long tag_index = materials[part->material_index].render_method.index;
    const c_render_method *tag = TAG_GET('rm  ', c_render_method, tag_index);
    bool enabled = false;
    if (::render_method_submit(tag_index, (c_render_method const *)(const c_render_method *)tag, (e_vertex_type)mesh->vertex_type,
            (e_transfer_vector_vertex_types)kind, (e_entry_point)mode, 0))
    {
        if (tag->get_postprocess_definition()->flags & 2) {
            rasterizer_set_alpha_test_enabled(1, (intptr_t)part >> 4);
            enabled = true;
        }
        {
            int start;
            int count;
#if !defined(_XBOX) || defined(__clang__)
            if (custom_helmet) {
                // the shell with the helmet's material, the visor's indices (the last ones) with the retail visor's
                const long shell = custom_helmet->index_count - custom_helmet->visor_index_count;
                if (part->index_start == 0)
                    c_rasterizer::draw_indexed_primitive(buffer, 0, resource->get_vertex_count(), 0, shell);
                else
                    c_rasterizer::draw_indexed_primitive(buffer, 0, resource->get_vertex_count(), shell, custom_helmet->visor_index_count);
                if (enabled)
                    rasterizer_set_alpha_test_enabled(0, 0);
                return;
            }
#endif
            if (!selection) {
                count = part->index_count;
                start = part->index_start;
            } else {
                start = -1;
                int last = -1;
                int i = 0;
                if (part->subpart_count > 0)
                do {
                    if ((1 << (i & 31)) & selection[i >> 5]) {
                        const s_subpart *range = &static_cast<const s_subpart *>(mesh->subparts.address)[part->first_subpart + i];
                        if (start == -1) {
                            start = range->index_start;
                            last = range->index_count + start - 1;
                        } else {
                            unsigned short first = range->index_start;
                            if (first != last + 1) {
                                c_rasterizer::draw_indexed_primitive(buffer, 0, resource->get_vertex_count(), start, last - start + 1);
                                start = range->index_start;
                                last = range->index_count + start - 1;
                            } else {
                                last = range->index_count + first - 1;
                            }
                        }
                    }
                    i++;
                } while (i < part->subpart_count);
                if (start == -1)
                {
                    if (enabled)
                        rasterizer_set_alpha_test_enabled(0, 0);
                    return;
                }
                count = last - start + 1;
            }
            c_rasterizer::draw_indexed_primitive(buffer, 0, resource->get_vertex_count(), start, count);
        }
    }
    if (enabled)
        rasterizer_set_alpha_test_enabled(0, 0);
}


static __forceinline c_decal_system *render_mesh_decal_get_parent_system(const c_decal *decal)
{
    s_data_array *array = (s_data_array *)g_decal_system_data;
    return datum_get<c_decal_system>(array, decal->m_system_index);
}

static __forceinline const c_decal_definition *render_mesh_decal_get_definition(const c_decal *decal)
{
    const s_decals_system_definition *system = (const s_decals_system_definition *)
        TAG_GET('decs', s_decals_system_definition, render_mesh_decal_get_parent_system(decal)->m_definition_index);
    return &system->decals[decal->m_definition_index];
}

// @address 0x230668 ?render@c_decal@@QBAXXZ
void c_decal::render() const
{
    const c_decal_definition *definition = render_mesh_decal_get_definition(this);
    const c_decal_system *system = render_mesh_decal_get_parent_system(this);
    long pass = definition->pass;
    BOOL enabled = TRUE;
    c_rasterizer::get_device()->SetVertexShaderConstantB(2, &enabled, 1);
    x_currently_submitting_decal = this;
    unsigned long flags = definition->flags;
    if (!::render_method_submit(system->m_definition_index, &definition->shader,
            (e_vertex_type)(((~(flags >> 1)) << 2) & 4), _transfer_vector_vertex_none, _entry_point_default, 0))
        return;
    x_currently_submitting_decal = 0;
    if (pass == c_decal_definition::_pass_default) {
        if (definition->flags & 1) {
            D3DDevice_SetRenderState_ColorWriteEnable(c_rasterizer::get_device(), 15);
            // match: 0x230668: the constant-mode blend setup is inlined here; a call to the shared method stays a call.
            if (c_rasterizer::g_current_separate_alpha_blend_mode != c_rasterizer::_separate_alpha_blend_constant_alpha) {
                c_rasterizer::g_current_separate_alpha_blend_mode = c_rasterizer::_separate_alpha_blend_constant_alpha;
                c_rasterizer::get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, 1);
                c_rasterizer::get_device()->SetRenderState(D3DRS_BLENDOPALPHA, 0);
                c_rasterizer::get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, 14);
                c_rasterizer::get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, 7);
            }
            c_rasterizer::get_device()->SetRenderState(D3DRS_BLENDFACTOR, (long)(definition->multiplier * 255.0f) << 24);
        } else {
            D3DDevice_SetRenderState_ColorWriteEnable(c_rasterizer::get_device(), 7);
        }
        if ((unsigned char)((definition->flags >> 1) & 1))
            rasterizer_set_packed_blend_state(c_rasterizer::get_device(), 1, 0x10706);
    }

    float fade = decals_system_get_distance_fade(system) * get_fade();
    ::c_rasterizer::set_pixel_shader_constant(32, 1, (real_vector4d const *)&fade);
    ::c_rasterizer::set_vertex_shader_constant(228, 1, (real_vector4d const *)&m_texture_origin);
    if ((unsigned char)((m_flags >> 1) & 1)) {
        D3DDevice_DrawVerticesUP(c_rasterizer::get_device(), D3DPT_TRIANGLESTRIP, 4, m_vertices, 32);
    } else {
        c_rasterizer::set_vertex_stream(&((const c_mesh_allocator<c_rasterizer_vertex_buffer,
        rasterizer_vertex_world> *)get_vertex_allocator())->m_buffer);
        c_rasterizer::draw_indexed_primitive(
            &((const c_mesh_allocator<c_rasterizer_index_buffer, unsigned short> *)get_index_allocator())->m_buffer,
            get_vertex_start(),
            m_first_cache_count,
            get_index_start(),
            m_second_cache_count);
    }
}


// @address 0x459f78 ?render_dynamic_mesh@@YAXPAXJJJJPAUs_shader_extern_info@@_N@Z
void render_dynamic_mesh(void *vertices,
        long primitive_count,
        long render_method_index,
        long cull_mode,
        long entry_point,
        struct s_shader_extern_info *shader_extern_info,
        bool)
{
    bool submitted = true;
    if (shader_extern_info != 0)
    {
        render_method_submit_set_extern_info(
            31 - _CountLeadingZeros(-((long)g_active_structure_bsp_mask) & ((long)g_active_structure_bsp_mask)), shader_extern_info);
        if (entry_point >= 5)
            render_objects_set_lighting_constants(&shader_extern_info->lighting, 0, entry_point);
    }
    D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), cull_mode);
    if (render_method_index != -1)
        submitted = ::render_method_submit(render_method_index,
        (c_render_method const *)TAG_GET('rm  ',
        const c_render_method,
        render_method_index),
        _vertex_type_world,
            _transfer_vector_vertex_none, (e_entry_point)entry_point, 0);
    if (submitted != 0)
        c_rasterizer::get_device()->DrawPrimitiveUP(g_primitive_types[c_rasterizer_index_buffer::_primitive_type_triangle_list],
        primitive_count,
        vertices,
        32);
    if (shader_extern_info != 0)
    {
        c_render_method_data::m_valid = false;
        render_method_submit_valid();
    }
}
