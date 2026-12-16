#ifndef PORT_DATA_CUSTOM_HELMET_H
#define PORT_DATA_CUSTOM_HELMET_H

/*
 * Custom helmets ([display] custom_helmet, HALO3_CUSTOM_HELMET; off by default): show one of the multiplayer
 * Spartan's helmets (the one shaded with mp_ryu, Hayabusa) as data/custom_armor/<folder>/helmet.h3armor, a file made
 * by port/tools/armor-converter/armor-converter.html (its format is described there).
 *
 * Only the loaded copy of the mesh changes, on this PC: the map files, the tags and the sizes of the buffers stay as
 * they are, and nothing is sent to other players. resource_swap.cpp calls it on a page just converted to host order.
 */

#include <stdint.h>

/* The Spartan render model's resource (mp_masterchief and the main menu's spartan_cheap): how many buffers it has,
 * and the helmet's. Retail data; a resource that differs in any of these is left alone. */
enum {
    k_custom_helmet_model_vertex_buffers = 82,
    k_custom_helmet_model_index_buffers = 41,
    k_custom_helmet_vertex_buffer = 66,   /* skinned, 32 bytes a vertex */
    k_custom_helmet_lighting_buffer = 67, /* quadratic PRT, 12 bytes a vertex */
    k_custom_helmet_index_buffer = 33,    /* one triangle strip, 16-bit */
    k_custom_helmet_vertex_count = 1465,
    k_custom_helmet_index_count = 2503,
    k_custom_helmet_max = 20, /* extra helmets at most (11 retail + 20 fills the 31 choices Halo 3 keeps): the setting's folders, separated by commas */
};

/* Whether a custom helmet is chosen and its file is valid (read once; the setting needs a restart). */
int port_custom_helmet_enabled(void);
/* Whether they are offered and drawn now: loaded, and [display] custom_cosmetics on (live). */
int port_custom_helmet_shown(void);

/* Measures the retail helmet's mesh as a resource page is converted (every buffer in host order and of the sizes
 * above); changes nothing. Returns 0 if the mesh does not look like the helmet's. */
int port_custom_helmet_write(uint8_t *vertices, uint8_t *lighting, uint8_t *indices);

/* A version 2 file (a triangle list of up to 65535 vertices and indices) is too big for the retail buffers: the
 * renderer draws it from buffers of its own in place of the retail helmet (tu/graphicslibxbox/render_mesh.cpp, through
 * include/render/render_custom_helmet.h). The counts are 0 until a version 2 file is loaded and the retail helmet was
 * found in a loaded resource. _fill writes the skinned vertices (32 bytes each), the PRT (12 bytes each) and the 16-bit
 * indices, host order. */
#ifdef __cplusplus
extern "C" {
#endif
int PORT_MS_ABI port_custom_helmet_available(void); /* a valid version 2 file is chosen: an extra helmet exists */
int PORT_MS_ABI port_custom_helmet_count(void);     /* how many (0..k_custom_helmet_max), in the setting's order */
int PORT_MS_ABI port_custom_helmet_folder(int helmet, char *out, unsigned long capacity); /* its folder's name */
/* Which helmet the large_ functions below describe (the renderer's, before it draws one). */
void PORT_MS_ABI port_custom_helmet_select(int helmet);
unsigned int PORT_MS_ABI port_custom_helmet_large_vertex_count(void);
unsigned int PORT_MS_ABI port_custom_helmet_large_index_count(void);
unsigned int PORT_MS_ABI port_custom_helmet_large_visor_index_count(void); /* the last ones: drawn as the visor */
int PORT_MS_ABI port_custom_helmet_large_fill(void *vertices, void *lighting, void *indices);
#ifdef __cplusplus
}
#endif

#endif /* PORT_DATA_CUSTOM_HELMET_H */
