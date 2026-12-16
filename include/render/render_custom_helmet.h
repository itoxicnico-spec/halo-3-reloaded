#ifndef RENDER_RENDER_CUSTOM_HELMET_H
#define RENDER_RENDER_CUSTOM_HELMET_H

// PC: an extra helmet ([display] custom_helmet, HALO3_CUSTOM_HELMET; off by default; port/data/custom_helmet.h).
//
// The chosen folder's version 2 helmet file (data/custom_armor/<folder>/helmet.h3armor) becomes one more entry at the
// end of the Spartan's helmet list, named after the folder; no retail helmet changes. Its number is one past the last
// retail helmet's: the profile keeps it, and other players receive it like any other (Halo 3 allows up to 31); a game
// without the file treats it as no helmet choice. A Spartan wearing it keeps the default helmet mesh in its placement;
// the renderer draws the custom helmet in place of that helmet region (render_objects.cpp): from buffers of its own
// (render_mesh_part, through the Hayabusa helmet mesh's vertex layout and material), with the folder's own textures in
// place of the material's (helmet_color.png; helmet_detail.png, helmet_mask.png and helmet_flat_normal.png neutral),
// past the cached command buffers.

#if !defined(_XBOX) || defined(__clang__)
struct s_render_geometry;
struct s_mesh;
class c_rasterizer_texture_ref;

extern "C" int __cdecl port_custom_helmet_available(void);
extern "C" int __cdecl port_config_custom_helmet(char *out, unsigned long capacity); // the setting's value
extern "C" int __cdecl port_custom_helmet_count(void); // how many extra helmets (the setting's folders, in order)
extern "C" int __cdecl port_custom_helmet_folder(int helmet, char *out, unsigned long capacity); // one's folder
extern "C" void __cdecl port_custom_helmet_select(int helmet); // which one the large_ functions describe
extern "C" unsigned int __cdecl port_custom_helmet_large_vertex_count(void);
extern "C" unsigned int __cdecl port_custom_helmet_large_index_count(void);
extern "C" unsigned int __cdecl port_custom_helmet_large_visor_index_count(void);
extern "C" int __cdecl port_custom_helmet_large_fill(void *vertices, void *lighting, void *indices);

// Whether render_mesh_part draws this mesh from the large helmet's buffers: only while the extra helmet is drawn
// (render_mesh.cpp).
extern "C" bool render_mesh_part_uses_custom_helmet(const s_render_geometry *geometry, const s_mesh *mesh);

// The first extra helmet's place in the Spartan's helmet list, -1 when there is none (objects/model_customization.cpp;
// extra helmet n is at custom_helmet_choice() + n, below custom_helmet_choice() + custom_helmet_count()), the helmet
// for a list place (-1 when it is a retail one), and the helmet region's name (the retail helmets' override region).
extern "C" long custom_helmet_choice(void);
extern "C" long custom_helmet_count(void);
extern "C" long custom_helmet_for_choice(long choice);
extern "C" long custom_helmet_region_name(void);
// The string ids of extra helmet n's name and description in the helmet list (blamlibxbox/text_group.cpp gives their
// text): k_custom_helmet_name_string_id + 2n and the one after it.
const long k_custom_helmet_name_string_id = 0x7ffffff0;
const long k_custom_helmet_description_string_id = 0x7ffffff1;

// Which extra helmet a main menu character wears (c_gui_model_widget.cpp says; -1 none), and which one an object wears
// (blamlibxbox/players.cpp; -1 none).
extern "C" void custom_helmet_set_menu_object(long object_index, long helmet);
extern "C" long custom_helmet_worn_by(long object_index);

// While the renderer draws an extra helmet (render_objects.cpp): which one, the material it borrows, and in
// render_mesh.cpp the Hayabusa helmet mesh whose layout it takes, and the folder's textures for the material's slots.
extern "C" bool g_custom_helmet_drawing;
extern "C" long g_custom_helmet_index;
extern "C" long g_custom_helmet_material;
extern "C" long render_mesh_custom_helmet_mesh_index(const s_render_geometry *geometry);
extern "C" bool render_mesh_custom_helmet_texture(long bitmap_group_index, c_rasterizer_texture_ref *texture);

// [display] visor_color (include/interface/modern_armory_setting.h): sets a Spartan visor material's colours to the
// chosen one (or back to its own gold), and returns whether the part was recoloured, so it is sent past the cached
// command buffers, which hold its own constants (render_mesh.cpp).
struct s_part;
struct geometry_material;
extern "C" bool render_mesh_visor_color_prepare(const s_part *part, const geometry_material *materials);
#endif

#endif // RENDER_RENDER_CUSTOM_HELMET_H
