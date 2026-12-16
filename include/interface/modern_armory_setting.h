#ifndef INTERFACE_MODERN_ARMORY_SETTING_H
#define INTERFACE_MODERN_ARMORY_SETTING_H

// PC: the Modern Armory setting ([display] modern_armory, HALO3_MODERN_ARMORY; live: Start Menu > Settings >
// Gameplay / HUD). Off by default: Settings > Appearance > Model is Halo 3's own. On, that screen takes LB/RB to change
// the armor slot, Left/Right to change the piece at once, Y for the default piece and X for random armor; the camera
// moves to the piece being changed and the preview is bigger (tu/interfacelibxbox/start_menu_settings_appearance_model.cpp).

#if !defined(_XBOX) || defined(__clang__)
extern "C" int __cdecl port_config_modern_armory(void); // 1 on, 0 off
// [display] visor_color (live): the Spartan visor's colour on this PC, 0 gold (Halo 3's own) .. 7 pink
extern "C" int __cdecl port_config_visor_color(void);
extern "C" void __cdecl port_config_set_visor_color(int index); // sets it and saves halo3.ini
extern "C" void __cdecl port_config_visor_unprotect(void *constants, unsigned long size); // the tags are mapped read-only

const long k_visor_color_count = 8;

// The colours by index: their names, and the visor's base colour (gold is the retail visor's own constant 2).
static const wchar_t *const k_visor_color_names[k_visor_color_count] = {
    L"Gold", L"Silver", L"Blue", L"Green", L"Red", L"Black", L"Purple", L"Pink" };
static const float k_visor_color_rgb[k_visor_color_count][3] = {
    { 0.7686f, 0.4706f, 0.2235f }, { 0.74f, 0.77f, 0.81f }, { 0.18f, 0.42f, 0.95f }, { 0.22f, 0.80f, 0.32f },
    { 0.90f, 0.16f, 0.13f }, { 0.05f, 0.05f, 0.06f }, { 0.55f, 0.24f, 0.86f }, { 0.96f, 0.36f, 0.68f } };

static __forceinline long modern_armory_visor_color()
{
    const long index = port_config_visor_color();
    return index >= 0 && index < k_visor_color_count ? index : 0;
}

static __forceinline bool modern_armory_setting_enabled()
{
    return port_config_modern_armory() != 0;
}

// [display] custom_cosmetics (live; Start Menu > Settings > Gameplay / HUD): off by default, Halo 3's own armor. On,
// every armor piece is unlocked, the custom helmets are offered and seen on other players, and Settings > Appearance >
// Colors has a Visor Color row under Halo 3's colour rows (start_menu_settings_appearance_colors.cpp), the visor's
// colour on this PC (render_mesh.cpp).
extern "C" int __cdecl port_config_custom_cosmetics(void);

static __forceinline bool custom_cosmetics_enabled()
{
    return port_config_custom_cosmetics() != 0;
}

// The Visor Color row as the colours pane lays it out (its update) and the window manager draws it after the pane's
// widgets (appearance_colors_visor_render): in window pixels, under the last of Halo 3's colour rows.
struct s_appearance_visor_row
{
    bool visible;
    bool focused;
    long visor;
    float x0, y0, x1, y1;
};
extern s_appearance_visor_row g_appearance_visor_row;
#else
static __forceinline bool modern_armory_setting_enabled() { return false; }
#endif

#endif // INTERFACE_MODERN_ARMORY_SETTING_H
