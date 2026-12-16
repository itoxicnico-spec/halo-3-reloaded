// interfacelibxbox/start_menu_settings_appearance_model.obj: from the records 0x4baab0 0x4baae8 0x4bac00 0x4bace0 0x4bad30 0x4bae50 0x4bafc8 0x4bb0f0 0x4bb258 0x4bb300 0x4bb598 0x4bb670 0x4bb8b8 0x4bb9d8 0x4bbb00 0x4bbb88 0x4bbc70 0x4bbda8 0x4bbee8
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "interface/gui_screen_widget_legacy.h"
#include "shell/shell.h"
#include "interface/gui_widget_tree.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_player_profile.h"
#include <stddef.h>
#include "game/player_types.h"
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "interface/gui_screens/start_menu/panes/settings_appearance_model/start_menu_settings_appearance_model.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/customization_types.h"
#include "interface/user_interface_allocation.h"
#include "math/real_math_types.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_animation_transform.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/c_gui_group_widget.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/list_widget_definition.h"
#include "interface/gui_model_widget_types.h"
#include "interface/user_interface_utilities.h"
#include "objects/model_customization_types.h"
#include "objects/model_customization.h"
#include "interface/gui_data.h"
#include "interface/gui_widget.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "interface/c_gui_widget.h"
#include "tag_files/string_ids.h"
#include <new>
// @address 0x4bace0 ?get_column_names@c_model_customization_selections_datasource@@UAAXQAJPAJ@Z
// @address 0x47d8a0 ?set_model_customization_selection@c_player_profile_interface@@QAAXW4e_player_model_choice@@JD_N@Z
// @address 0x4bb258 ?update@c_start_menu_settings_appearance_model@@UAAXK@Z
// @address 0x4bb0f0 ?initialize_datasource@c_start_menu_settings_appearance_model@@UAAXXZ
// @address 0x4bb300 ?update_model_widget@c_start_menu_settings_appearance_model@@AAAX_N@Z
// @address 0x4bb670 ?handle_controller_input_message@c_start_menu_settings_appearance_model@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4bbda8 ?get_model_customization_selection_name@@YA_NPAVc_gui_screen_widget@@JJJPAJ@Z
// @address 0x4bbee8 ?get_current_model_selection_area_and_item_index@@YA_NPAVc_gui_screen_widget@@PAJ1@Z
// @address 0x4baab0 ?get_column_names@c_settings_appearance_model_sidebar_items_datasource@@UAAXQAJPAJ@Z
// @address 0x4bac00 ?get_current_item_count_internal@c_model_customization_selections_datasource@@MAAJXZ
// @address 0x4bad30 ?get_integer_value@c_model_customization_selections_datasource@@UAA_NJJPAJ@Z
// @address 0x4bae50 ?get_string_id_value@c_model_customization_selections_datasource@@UAA_NJJPAJ@Z
// @address 0x1b7030 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x354d48 ?get_multiplayer_customized_model_character@@YAPAUs_multiplayer_customized_model_character@@W4e_player_model_choice@@@Z
// @address 0x47d618 ?set_player_model_choice@c_player_profile_interface@@QAAXW4e_player_model_choice@@_N@Z
// @address 0x47e070 ?get_hidden_unlockable_unlocked@c_player_profile_interface@@QBA_NJ@Z
// @address 0x489948 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x48bfa0 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x4baae8 ?get_string_id_value@c_settings_appearance_model_sidebar_items_datasource@@UAA_NJJPAJ@Z
// @address 0x4bbc70 ?get_current_model_customization_value@@YAJPAVc_player_profile_interface@@J@Z
// @address 0x47d7a0 ?get_model_customization_selection@c_player_profile_interface@@QBADW4e_player_model_choice@@J@Z
// @address 0x4bb598 ?add_model_customization_selections_datasource@c_start_menu_settings_appearance_model@@AAAXJW4e_controller_index@@@Z
// @address 0x4bb9d8 ?parse_xml_part_description@@YA_NPAXPA_WJ@Z
// @address 0x4bbb00 ?parse_xml_part_count_current@@YA_NPAXPA_WJ@Z
// @address 0x4bbb88 ?parse_xml_part_count_total@@YA_NPAXPA_WJ@Z
// @address 0x486f08 ?add_game_tag_parser@c_gui_screen_widget@@IAAXPAVc_game_tag_parser@@@Z
// @address 0x4bb8b8 ?submenu_invoked@c_start_menu_settings_appearance_model@@UAAXPAVc_gui_list_widget@@@Z
// @address 0x52750 ??_7c_settings_appearance_model_sidebar_items_datasource@@6B@
// @address 0x4c0ee0 ??_Gc_settings_appearance_model_sidebar_items_datasource@@UAAPAXI@Z
// @address 0x4c0ee0 ??_Ec_settings_appearance_model_sidebar_items_datasource@@UAAPAXI@Z

#if !defined(_XBOX) || defined(__clang__)
#include "interface/modern_armory_setting.h"
#include "camera/observer.h"
#include "interface/user_interface_sound.h"
#include "interface/c_gui_text_widget.h"
#include <math.h>
extern "C" void port_write_error(const char *text);

// PC: the Modern Armory setting (include/interface/modern_armory_setting.h). Everything here runs only with it on.
namespace {

// The armor slot an area of the sidebar sets: 0 helmet, 1 left shoulder, 2 right shoulder, 3 body; -1 none.
long modern_armory_slot(long area)
{
    switch (area)
    {
    case _start_menu_string_helmet: return 0;
    case _start_menu_string_leftshoulder: return 1;
    case _start_menu_string_rightshoulder: return 2;
    case _string_id_body: return 3;
    }
    return -1;
}

// The selection values of an area's datasource that can be worn (not shown as locked), in list order.
long modern_armory_values(c_gui_data *data, long *values, long capacity)
{
    long count = 0;
    for (long element = data->get_first_element_handle(); element != -1 && count < capacity;
        element = data->get_next_element_handle(element))
    {
        long value = -1, name = -1;
        if (!data->get_integer_value(element, _string_id_value, &value))
            continue;
        if (data->get_string_id_value(element, _string_id_name, &name) && name == _string_id_locked)
            continue;
        values[count++] = value;
    }
    return count;
}

bool modern_armory_wear(c_player_profile_interface *profile, long area, long value)
{
    if (area == _start_menu_string_model)
    {
        profile->set_player_model_choice((e_player_model_choice)PIN(value, 0, 1), 1);
        return true;
    }
    const long slot = modern_armory_slot(area);
    if (slot < 0)
        return false;
    profile->set_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), slot, (char)value, 1);
    return true;
}

// The camera, eased to frame the area being changed: how far out (a fraction of the model widget's zoom range,
// which the right stick moves through: 0 the head close up, 1 the whole Spartan) and the turn (degrees) that brings
// a shoulder toward the camera.
struct s_modern_armory_camera
{
    const void *screen;
    long area;
    unsigned long settle_until;
    unsigned long last_time;
    unsigned long random;
};
s_modern_armory_camera g_modern_armory_camera = { 0, -1, 0, 0, 0x9e3779b9u };
long g_modern_armory_color_row = -1; // the armory's colour row in focus (0 primary, 1 secondary, 2 visor), -1 a slot
const long k_modern_armory_color_count = 30; // Halo 3's armor colours (e_player_color_index)

void modern_armory_camera_target(long area, float *zoom, float *yaw)
{
    *zoom = 0.0f;
    *yaw = 0.0f;
    switch (area)
    {
    // the armory shows the whole Spartan, turned a little toward a shoulder being changed
    case _start_menu_string_model: *zoom = 1.0f; break;
    case _start_menu_string_helmet: *zoom = 1.0f; break;
    case _start_menu_string_leftshoulder: *zoom = 1.0f; *yaw = 30.0f; break;
    case _start_menu_string_rightshoulder: *zoom = 1.0f; *yaw = 330.0f; break;
    case _string_id_body: *zoom = 1.0f; break;
    }
}

c_gui_model_widget *modern_armory_model(c_gui_widget *screen)
{
    c_gui_widget *group = gui_widget_find_child_by_name(screen, _gui_group_widget);
    return group ? (c_gui_model_widget *)gui_widget_find_child_by_name(group, _gui_model_widget) : 0;
}

// The bigger preview. Halo 3's screen (bounds centred on the screen, 1152 x 640) draws the Spartan in a 236 x 335 box,
// framed by four bars and the emblem, right of a sidebar 490 wide. The sidebar's bars, its piece names, the piece's
// name and its description end 20 to 170 sooner, and the box grows 50 left, 130 right and 45 up: 416 x 380. A widget
// moves only while it has its retail bounds, so this can run every frame.
bool modern_armory_near(float a, float b) { return a > b - 3.0f && a < b + 3.0f; }

bool modern_armory_bounds(c_gui_widget *widget, float x0, float y0, float x1, float y1)
{
    s_runtime_core_widget_definition *core = widget->get_core_definition();
    real_rectangle2d &bounds = core->authored_bounds;
    return modern_armory_near(bounds.x0, x0) && modern_armory_near(bounds.x1, x1) &&
        (y0 == 9999.0f || modern_armory_near(bounds.y0, y0)) && (y1 == 9999.0f || modern_armory_near(bounds.y1, y1));
}

void modern_armory_move(c_gui_widget *widget, float dx0, float dy0, float dx1, float dy1)
{
    s_runtime_core_widget_definition *core = widget->get_core_definition();
    core->authored_bounds.x0 += dx0;
    core->authored_bounds.x1 += dx1;
    core->authored_bounds.y0 += dy0;
    core->authored_bounds.y1 += dy1;
    core->current_bounds = core->authored_bounds;
    scale_and_position_rectangle_for_display_resolution(widget->get_type(), &core->current_bounds,
        (e_widget_anchoring)core->unknown);
}

void modern_armory_layout(c_gui_widget *widget, long depth)
{
    const float any = 9999.0f;
    for (c_gui_widget *child = widget->get_children(); child; child = child->get_next())
    {
        switch (child->get_type())
        {
        case _gui_model_widget:
            if (modern_armory_bounds(child, 176, -145, 412, 190))
            {
                // The armory's stage, centred: -150..150 across, -250..280 down (Halo 3's box: 176..412, -145..190).
                modern_armory_move(child, -326, -105, -262, 90);
                // The model widget's field of view spans its width: narrow it with the box so the Spartan keeps
                // Halo 3's framing top to bottom (shown bigger in the taller box).
                const float k_aspect_ratio = (300.0f / 530.0f) / (236.0f / 335.0f) * 1.6f; // and wider: the whole Spartan
                c_gui_model_widget *model = (c_gui_model_widget *)child;
                for (long i = 0; i < 2; i++)
                {
                    float &fov = model->m_definition.elements[i].field_of_view;
                    const float degrees = fov != 0.0f ? fov : g_observer_default_field_of_view * 57.29578f;
                    fov = 2.0f * (float)atan(tan(degrees * 0.0087266462f) * k_aspect_ratio) * 57.29578f;
                }
            }
            break;
        case _gui_bitmap_widget:
            if (modern_armory_bounds(child, 170, -151, 176, 191)) modern_armory_move(child, -50, -45, -50, 0);        // left bar
            else if (modern_armory_bounds(child, 170, -151, 418, -145)) modern_armory_move(child, -50, -45, 130, -45); // top bar
            else if (modern_armory_bounds(child, 412, -151, 418, 191)) modern_armory_move(child, 130, -45, 130, 0);    // right bar
            else if (modern_armory_bounds(child, 170, 190, 418, 245)) modern_armory_move(child, -50, 0, 130, 0);       // bottom panel
            else if (modern_armory_bounds(child, 307, 133, 407, 233)) modern_armory_move(child, 130, 0, 130, 0);       // emblem
            else if (modern_armory_bounds(child, -355, any, 135, any)) modern_armory_move(child, 0, 0, -40, 0);        // row and name bars
            break;
        case _gui_text_widget:
        {
            const long column = ((c_gui_text_widget *)child)->definition.string_list;
            if (modern_armory_bounds(child, -335, 37, 115, 201)) modern_armory_move(child, 0, 0, -20, 44);             // description: room for the controls
            else if (modern_armory_bounds(child, -335, any, 115, any)) modern_armory_move(child, 0, 0, -20, 0);        // the piece's name
            else if (column == _string_id_value && modern_armory_bounds(child, -35, any, 265, any)) modern_armory_move(child, 0, 0, -170, 0);
            break;
        }
        default:
            break;
        }
        if (depth < 6)
            modern_armory_layout(child, depth + 1);
    }
}
// The first time the screen opens with the setting on, the log lists its widgets and their bounds (to fit the layout).
void modern_armory_trace(c_gui_widget *widget, long depth)
{
    for (c_gui_widget *child = widget->get_children(); child; child = child->get_next())
    {
        const real_rectangle2d &b = child->get_core_definition()->authored_bounds;
        char text[160];
        csnzprintf(text, sizeof(text), "port: armory: %*s type %d name %lx bounds %d %d %d %d\n", (int)depth * 2, "",
            (int)child->get_type(), (unsigned long)child->get_name(), (int)b.x0, (int)b.y0, (int)b.x1, (int)b.y1);
        port_write_error(text);
        if (depth < 6)
            modern_armory_trace(child, depth + 1);
    }
}

} // namespace
void modern_armory_view_update(c_gui_screen_widget *screen);
#endif

class c_model_customization_selections_datasource : public c_gui_ordered_data
{
public:
    c_model_customization_selections_datasource(c_player_profile_interface *profile, long name)
        : m_profile(profile), m_name(name)
    {
    }
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
protected:
    virtual long get_current_item_count_internal();
public:
    c_player_profile_interface *m_profile;
    long m_name;
};

static __forceinline void add_column_name(long *column_names, long *column_count, long column_name)
{
    column_names[*column_count] = column_name;
    (*column_count)++;
}

void c_settings_appearance_model_sidebar_items_datasource::get_column_names(
    long *const column_names, long *column_count)
{
    *column_count = 0;
    add_column_name(column_names, column_count, _string_id_value);
    add_column_name(column_names, column_count, _string_id_description);
}

bool c_settings_appearance_model_sidebar_items_datasource::get_string_id_value(
    long element_handle, long value_name, long *value)
{
    bool success = false;
    if (element_handle != -1 && (value_name == _string_id_value || value_name == _string_id_description))
    {
        long area_name = -1;
        if (get_base_datasource()->get_string_id_value(element_handle, _string_id_name, &area_name))
        {
            c_gui_data *data = m_screen->find_data(area_name, 0);
            if (data)
            {
                long current_selection = get_current_model_customization_value(m_profile, area_name);
                if (get_model_customization_selection_name(m_screen, area_name, current_selection,
                    value_name == _string_id_value ? _string_id_name : _string_id_description, value))
                    success = true;
            }
        }
        success = true;
    }
    else
        success = get_base_datasource()->get_string_id_value(element_handle, value_name, value);
    return success;
}

#if !defined(_XBOX) || defined(__clang__)
#include "render/render_custom_helmet.h"

// The extra helmets' first row (render/render_custom_helmet.h): after the Spartan's retail helmets, one row each in
// the setting's order; -1 in any other list.
static long custom_helmet_row(c_player_profile_interface *profile, long list_name)
{
    if (profile->get_player_model_choice() != 0 || custom_helmet_choice() < 0)
        return -1;
    s_multiplayer_customized_model_character *character = get_multiplayer_customized_model_character((e_player_model_choice)0);
    if (!character || character->regions.count() < 1 || character->regions[0].name != list_name)
        return -1;
    s_multiplayer_customized_model_region *region = &character->regions[0];
    long visible = 0;
    for (long j = 0; j < region->permutations.count(); j++)
    {
        s_multiplayer_customized_model_permutation *item = &region->permutations[j];
        if ((item->flags & 2) == 0 || profile->get_hidden_unlockable_unlocked(item->unlockable))
            visible++;
    }
    return visible;
}
#endif

long c_model_customization_selections_datasource::get_current_item_count_internal()
{
    long result = 0;
#if !defined(_XBOX) || defined(__clang__)
    if (custom_helmet_row(m_profile, m_name) >= 0)
        result += custom_helmet_count();
#endif
    s_multiplayer_customized_model_character *character =
        get_multiplayer_customized_model_character((e_player_model_choice)m_profile->get_player_model_choice());

    if (character != 0) {
        long count = character->regions.count();
        for (long i = 0; i < count; i++) {
            s_multiplayer_customized_model_region *regions = character->regions.begin();
            s_multiplayer_customized_model_region *selection = &regions[i];
            if (selection->name == m_name) {
                for (long j = 0; j < selection->permutations.count(); j++) {
                    s_multiplayer_customized_model_permutation *permutations = selection->permutations.begin();
                    s_multiplayer_customized_model_permutation *item = &permutations[j];
                    if ((item->flags & 2) == 0 || m_profile->get_hidden_unlockable_unlocked(item->unlockable))
                        result++;
                }
                break;
            }
        }
    }

    return result;
}

void c_model_customization_selections_datasource::get_column_names(
    long *const column_names, long *column_count)
{
    *column_count = 0;
    add_column_name(column_names, column_count, _string_id_value);
    add_column_name(column_names, column_count, _string_id_name);
    add_column_name(column_names, column_count, _string_id_description);
}

bool c_model_customization_selections_datasource::get_integer_value(
    long element_handle, long value_name, long *value)
{
    bool success = false;
#if !defined(_XBOX) || defined(__clang__)
    const long extra_row = element_handle != -1 ? custom_helmet_row(m_profile, m_name) : -1;
    if (value_name == _string_id_value && extra_row >= 0 && element_handle >= extra_row &&
        element_handle < extra_row + custom_helmet_count())
    {
        *value = custom_helmet_choice() + (element_handle - extra_row);
        return true;
    }
#endif
    if (value_name == _string_id_value) {
        s_multiplayer_customized_model_character *character =
            get_multiplayer_customized_model_character((e_player_model_choice)m_profile->get_player_model_choice());

        if (element_handle != -1 && character != 0) {
            for (long i = 0; i < character->regions.count(); i++) {
                s_multiplayer_customized_model_region *regions = character->regions.begin();
                s_multiplayer_customized_model_region *selection = &regions[i];
                if (selection->name == m_name && element_handle >= 0 && element_handle < selection->permutations.count()) {
                    long visible_index = 0;
                    for (long j = 0; j < selection->permutations.count(); j++) {
                        s_multiplayer_customized_model_permutation *permutations = selection->permutations.begin();
                        s_multiplayer_customized_model_permutation *item = &permutations[j];
                        if ((item->flags & 2) == 0 || m_profile->get_hidden_unlockable_unlocked(item->unlockable)) {
                            if (element_handle == visible_index) {
                                *value = j;
                                success = true;
                                break;
                            }
                            visible_index++;
                        }
                    }
                }
            }
        }
    }
    return success;
}

bool c_model_customization_selections_datasource::get_string_id_value(
    long element_handle, long value_name, long *value)
{
    bool success = false;
#if !defined(_XBOX) || defined(__clang__)
    const long extra_row = element_handle != -1 ? custom_helmet_row(m_profile, m_name) : -1;
    if (extra_row >= 0 && element_handle >= extra_row && element_handle < extra_row + custom_helmet_count() &&
        (value_name == _string_id_name || value_name == _string_id_description))
    {
        *value = (value_name == _string_id_name ? k_custom_helmet_name_string_id : k_custom_helmet_description_string_id) +
            2 * (element_handle - extra_row);
        return true;
    }
#endif
    s_multiplayer_customized_model_character *character =
        get_multiplayer_customized_model_character((e_player_model_choice)m_profile->get_player_model_choice());

    if (element_handle != -1 && character != 0) {
        for (long i = 0; i < character->regions.count(); i++) {
            s_multiplayer_customized_model_region *regions = character->regions.begin();
            s_multiplayer_customized_model_region *selection = &regions[i];
            if (selection->name == m_name) {
                long visible_index = 0;
                for (long j = 0; j < selection->permutations.count(); j++) {
                    s_multiplayer_customized_model_permutation *permutations = selection->permutations.begin();
                    s_multiplayer_customized_model_permutation *item = &permutations[j];
                    if ((item->flags & 2) != 0 && !m_profile->get_hidden_unlockable_unlocked(item->unlockable))
                        continue;
                    else if (element_handle == visible_index) {
                        if ((item->flags & 1) != 0 && !m_profile->get_hidden_unlockable_unlocked(item->unlockable)) {
                            if (value_name != _string_id_name) {
                                if (value_name != _string_id_description)
                                    break;
                                else {
                                    *value = _string_id_locked_description;
                                    success = true;
                                    break;
                                }
                            }
                            else {
                                *value = _string_id_locked;
                                success = true;
                                break;
                            }
                        }
                        else if (value_name != _string_id_name) {
                            if (value_name != _string_id_description)
                                break;
                            else {
                                *value = item->description;
                                success = true;
                                break;
                            }
                        }
                        else {
                            *value = item->name;
                            success = true;
                            break;
                        }
                    }
                    else {
                        visible_index++;
                        continue;
                    }
                }
            }
        }
    }

    return success;
}

// @address 0x4bafc8 ?initialize@c_start_menu_settings_appearance_model@@UAAXXZ
void c_start_menu_settings_appearance_model::initialize()
{
    gui_screen_widget_initialize(this);
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<part-description", this, parse_xml_part_description));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<part-count-current", this, parse_xml_part_count_current));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<part-count-total", this, parse_xml_part_count_total));
}

void c_start_menu_settings_appearance_model::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    c_gui_widget *widget = get_child_widget(_gui_text_widget, _start_menu_string_part_count);
    update_model_widget(false);
    if (widget)
    {
        bool visible = true;
        long area, item;
        if (get_current_model_selection_area_and_item_index((c_gui_screen_widget *)this, &area, &item))
            visible = (_start_menu_string_model - area) != 0;
        widget->set_visible(visible);
    }
#if !defined(_XBOX) || defined(__clang__)
    if (modern_armory_setting_enabled())
    {
        static bool traced = false;
        if (!traced)
        {
            traced = true;
            modern_armory_trace(this, 0);
        }
        modern_armory_layout(this, 0);
        modern_armory_view_update((c_gui_screen_widget *)this);
        s_modern_armory_camera &camera = g_modern_armory_camera;
        if (camera.screen != this)
        {
            camera.screen = this;
            camera.area = -1;
            camera.last_time = current_milliseconds;
        }
        long area, item;
        if (get_current_model_selection_area_and_item_index((c_gui_screen_widget *)this, &area, &item) && area != camera.area)
        {
            camera.area = area;
            camera.settle_until = current_milliseconds + 900; // then the right stick has the camera again
        }
        c_gui_model_widget *model = modern_armory_model(this);
        const unsigned long elapsed = current_milliseconds - camera.last_time;
        camera.last_time = current_milliseconds;
        if (model && (long)(camera.settle_until - current_milliseconds) > 0)
        {
            s_runtime_model_widget_element *element = model->get_current_model_element();
            const float span = element ? element->upper - element->lower : 0.0f;
            float zoom, yaw;
            modern_armory_camera_target(camera.area, &zoom, &yaw);
            const float ease = 1.0f - (float)exp(-(double)(elapsed > 100 ? 100 : elapsed) / 110.0);
            if (span > 0.0f)
                model->m_zoom += (zoom * span - model->m_zoom) * ease;
            float turn = yaw - model->m_yaw;
            while (turn > 180.0f) turn -= 360.0f;
            while (turn < -180.0f) turn += 360.0f;
            model->m_yaw += turn * ease;
            model->handle_camera_input(0.0f, 0.0f); // keeps both in range and tells the pane
        }
    }
#endif
}

// @address 0x4bc288 ?update_render_state@c_start_menu_settings_appearance_model@@UAAXK@Z
void c_start_menu_settings_appearance_model::update_render_state(unsigned long current_milliseconds)
{
    e_controller_index controller_index = get_any_responding_controller();
    long color = controller_get(controller_index)->player_profile.customization.primary_change_color;
    c_gui_widget::update_render_state(current_milliseconds);
    c_gui_widget *child = get_child_widget(_gui_bitmap_widget, _start_menu_string_base_color);
    while (child != 0)
    {
        if (child->m_name == _start_menu_string_base_color)
            tint_widget_to_change_color(child, color, false);
        child = gui_widget_get_next_sibling_of_type(child, _gui_bitmap_widget);
    }
}

void c_start_menu_settings_appearance_model::update_model_widget(bool force)
{
    long value, area, item, kind, first;
    s_player_appearance appearance;
    if (get_current_model_selection_area_and_item_index((c_gui_screen_widget *)this, &area, &item))
    {
        c_gui_widget *group = gui_widget_find_child_by_name(this, _gui_group_widget);
        c_gui_widget *model = group ? gui_widget_find_child_by_name(group, _gui_model_widget) : 0;
        c_gui_data *data = find_data(area, 0);
        if (model && data)
        {
            ((c_gui_model_widget *)model)->reset_player_appearance();
            appearance = *((c_gui_model_widget *)model)->get_player_appearance();
            if (data->get_integer_value(item, _string_id_value, &value) &&
                data->get_string_id_value(item, _string_id_name, &kind) &&
                data->get_integer_value(0, _string_id_value, &first))
            {
                if (kind == _string_id_locked) value = first;
                switch (area)
                {
                case _start_menu_string_model: appearance.player_model_choice = (signed char)PIN(value, 0, 1); break;
                case _start_menu_string_helmet:
                appearance.model_permutations[appearance.player_model_choice][0] =
                    (unsigned char)PIN(value, 0, 31);
                break;
                case _start_menu_string_leftshoulder:
                appearance.model_permutations[appearance.player_model_choice][1] =
                    (unsigned char)PIN(value, 0, 31);
                break;
                case _start_menu_string_rightshoulder:
                appearance.model_permutations[appearance.player_model_choice][2] =
                    (unsigned char)PIN(value, 0, 31);
                break;
                case _string_id_body:
                appearance.model_permutations[appearance.player_model_choice][3] =
                    (unsigned char)PIN(value, 0, 31);
                break;
                }
            }
            ((c_gui_model_widget *)model)->set_player_appearance(&appearance, -1);
        }
    }
}

void c_start_menu_settings_appearance_model::add_model_customization_selections_datasource(long name, e_controller_index controller)
{
    c_player_profile_interface *profile = controller_get(controller)->get_player_profile_interface();
    c_model_customization_selections_datasource *data = new(0, 0, _ui_allocation_marker_dummy) c_model_customization_selections_datasource(profile, name);
    if (data)
    {
        if (data->initialize(name))
            this->add_datasource(data);
        else
        {
            data->~c_model_customization_selections_datasource();
            user_interface_free(data);
        }
    }
}

void c_start_menu_settings_appearance_model::initialize_datasource()
{
    gui_screen_widget_initialize_datasource(this);
    long controller_index = get_any_responding_controller();
    if ((unsigned long)controller_index <= 3 && controller_get((e_controller_index)controller_index)->in_use())
    {
        c_player_profile_interface *p = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
        long data_index = -1;
        c_gui_data *base = get_data(_start_menu_string_start_menu_game_items, &data_index);
        if (base)
        {
            void *memory = ::user_interface_malloc_tracked(sizeof(c_settings_appearance_model_sidebar_items_datasource), 0, 0);
            if (memory)
            {
                c_settings_appearance_model_sidebar_items_datasource *datasource =
                    new (memory) c_settings_appearance_model_sidebar_items_datasource(base, p, this);
                if (datasource->initialize())
                    add_datasource(datasource);
                else
                    ui_track_delete<c_gui_data>(datasource);
            }
        }
        add_model_customization_selections_datasource(_start_menu_string_helmet, (e_controller_index)controller_index);
        add_model_customization_selections_datasource(_start_menu_string_leftshoulder, (e_controller_index)controller_index);
        add_model_customization_selections_datasource(_start_menu_string_rightshoulder, (e_controller_index)controller_index);
        add_model_customization_selections_datasource(_string_id_body, (e_controller_index)controller_index);
    }
}

bool c_start_menu_settings_appearance_model::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    long event_type = message->get_event_type();
    long controller = message->get_controller();
    long component = message->get_component();
#if !defined(_XBOX) || defined(__clang__)
    // Modern Armory, anywhere on the pane: RT the next visor colour, LT the previous (saved in halo3.ini).
    if (modern_armory_setting_enabled() && event_type == _event_type_button_press && (component == 6 || component == 7))
    {
        const long now = port_config_visor_color();
        port_config_set_visor_color((now + (component == 7 ? 1 : k_visor_color_count - 1)) % k_visor_color_count);
        ::user_interface_play_sound(_ui_sound_horizontal_navigation, m_core_definition.sound_override_index);
        return true;
    }
    // Modern Armory, on the sidebar (no piece list open): LB/RB the slot, Left/Right the piece, Y default, X random.
    c_gui_list_widget *sidebar = (c_gui_list_widget *)get_child_widget(_gui_list_widget, _start_menu_string_start_menu_items);
    if (modern_armory_setting_enabled() && sidebar && !sidebar->has_active_submenu() && (unsigned long)controller <= 3 &&
        controller_get((e_controller_index)controller)->in_use())
    {
        c_player_profile_interface *profile = controller_get((e_controller_index)controller)->get_player_profile_interface();
        const bool press = event_type == _event_type_button_press;
        const long rows = sidebar->get_item_count(false);
        // the colour rows under the slots (Primary, Secondary, Visor): Down from the last slot, Left/Right the colour
        long &extra = g_modern_armory_color_row;
        if (extra < 0 && event_type == _event_type_tab_down && rows > 0 && sidebar->get_focused_item_index() == rows - 1)
        {
            extra = 0;
            ::user_interface_play_sound(_ui_sound_vertical_navigation, m_core_definition.sound_override_index);
            return true;
        }
        if (extra >= 0)
        {
            if (event_type == _event_type_tab_up || event_type == _event_type_tab_down)
            {
                extra += event_type == _event_type_tab_up ? -1 : 1;
                if (extra > 2)
                    extra = 2;
                ::user_interface_play_sound(_ui_sound_vertical_navigation, m_core_definition.sound_override_index);
                return true; // up from Primary: back on the last slot
            }
            if (event_type == _event_type_tab_left || event_type == _event_type_tab_right)
            {
                const long step = event_type == _event_type_tab_right ? 1 : -1;
                if (extra == 2)
                    port_config_set_visor_color((port_config_visor_color() + step + k_visor_color_count) % k_visor_color_count);
                else
                {
                    const long count = k_modern_armory_color_count;
                    const long now = extra == 0 ? (long)profile->get_primary_change_color() : (long)profile->get_secondary_change_color();
                    const e_player_color_index next = (e_player_color_index)(((now < 0 ? 0 : now) + step + count) % count);
                    if (extra == 0)
                        profile->set_primary_change_color(next, true);
                    else
                        profile->set_secondary_change_color(next, true);
                    update_model_widget(true);
                }
                ::user_interface_play_sound(_ui_sound_horizontal_navigation, m_core_definition.sound_override_index);
                return true;
            }
            if (press && component == 0)
                return true; // A: nothing to open, the colour is already worn
            if (press && (component == 4 || component == 5))
                extra = -1; // LB/RB: back to the slots
            else if (press && component == _controller_component_button_b)
            {
                extra = -1; // B: back to the slots (a second B leaves)
                ::user_interface_play_sound(_ui_sound_vertical_navigation, m_core_definition.sound_override_index);
                return true;
            }
            else if (press && (component == _controller_component_button_x || component == _controller_component_button_y))
                return true;
        }
        if (press && (component == 4 || component == 5) && rows > 0) // RB next slot, LB previous
        {
            const long row = (sidebar->get_focused_item_index() + (component == 4 ? 1 : rows - 1)) % rows;
            sidebar->set_focused_item_index(row, true);
            ::user_interface_play_sound(component == 4 ? _ui_sound_right_bumper : _ui_sound_left_bumper, m_core_definition.sound_override_index);
            return true;
        }
        long area = -1;
        c_gui_data *sidebar_data = sidebar->get_data();
        if (sidebar_data)
            sidebar_data->get_string_id_value(sidebar->get_focused_element_handle(), _string_id_name, &area);
        c_gui_data *parts = area == _start_menu_string_model ? 0 : find_data(area, 0);
        long values[64];
        const long count = parts ? modern_armory_values(parts, values, 64) : (area == _start_menu_string_model ? 2 : 0);
        if (area == _start_menu_string_model)
        {
            values[0] = 0;
            values[1] = 1;
        }
        const long current = get_current_model_customization_value(profile, area);
        long wear = -1;
        e_user_interface_sound_effect sound = _ui_sound_horizontal_navigation;
        if (count > 0 && (event_type == _event_type_tab_left || event_type == _event_type_tab_right))
        {
            long at = 0;
            while (at < count && values[at] != current)
                at++;
            wear = at == count ? values[0] : values[(at + (event_type == _event_type_tab_right ? 1 : count - 1)) % count];
        }
        else if (press && component == _controller_component_button_y && count > 0 && area != _start_menu_string_model)
        {
            wear = values[0];
            sound = _ui_sound_y_button;
        }
        else if (press && component == _controller_component_button_x)
        {
            static const long k_areas[4] = { _start_menu_string_helmet, _start_menu_string_leftshoulder,
                _start_menu_string_rightshoulder, _string_id_body };
            unsigned long &random = g_modern_armory_camera.random;
            random ^= (unsigned long)message->get_game_time_at_creation() * 2654435761u;
            for (long i = 0; i < 4; i++)
            {
                c_gui_data *data = find_data(k_areas[i], 0);
                long choices[64];
                const long n = data ? modern_armory_values(data, choices, 64) : 0;
                random ^= random << 13; random ^= random >> 17; random ^= random << 5;
                if (n > 0)
                    modern_armory_wear(profile, k_areas[i], choices[random % (unsigned long)n]);
            }
            update_model_widget(true);
            ::user_interface_play_sound(_ui_sound_x_button, m_core_definition.sound_override_index);
            return true;
        }
        if (wear != -1)
        {
            if (wear != current && modern_armory_wear(profile, area, wear))
                update_model_widget(true);
            ::user_interface_play_sound(sound, m_core_definition.sound_override_index);
            return true;
        }
    }
#endif
    if (event_type == _event_type_button_press && component == 0)
    {
        c_gui_widget *focused = get_focused_widget();
        c_gui_widget *item = focused && focused->get_type() == _gui_list_item_widget ? focused : 0;
        c_gui_list_widget *list = item ? gui_widget_get_parent_list_widget(item) : 0;
        c_gui_data *data = list ? list->get_data() : 0;
        if (list && data)
        {
            long value = -1;
            if ((unsigned long)controller <= 3 &&
                data->get_string_id_value(list->get_focused_element_handle(), _string_id_name, &value) && value != _string_id_locked)
            {
                c_player_profile_interface *profile = controller_get((e_controller_index)controller)->get_player_profile_interface();
                long selection = -1;
                if (data->get_integer_value(list->get_focused_element_handle(), _string_id_value, &selection))
                {
                    switch (list->m_name)
                    {
                    case _start_menu_string_model: profile->set_player_model_choice((e_player_model_choice)selection, 1); break;
                    case _start_menu_string_helmet:
                    profile->set_model_customization_selection(
                        (e_player_model_choice)profile->get_player_model_choice(), 0, (char)selection, 1);
                    break;
                    case _start_menu_string_leftshoulder:
                    profile->set_model_customization_selection(
                        (e_player_model_choice)profile->get_player_model_choice(), 1, (char)selection, 1);
                    break;
                    case _start_menu_string_rightshoulder:
                    profile->set_model_customization_selection(
                        (e_player_model_choice)profile->get_player_model_choice(), 2, (char)selection, 1);
                    break;
                    case _string_id_body:
                    profile->set_model_customization_selection(
                        (e_player_model_choice)profile->get_player_model_choice(), 3, (char)selection, 1);
                    break;
                    }
                    update_model_widget(1);
                    item->handle_widget_back_out();
                    handled = true;
                }
            }
            else
                ::user_interface_play_sound(_ui_sound_error, m_core_definition.sound_override_index);
        }
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_controller_input_message(message);
    return handled;
}

long get_current_model_customization_value(c_player_profile_interface *profile, long name)
{
    long result = -1;
    switch (name)
    {
    case _start_menu_string_model:
        result = profile->get_player_model_choice();
        break;
    case _start_menu_string_helmet:
        result = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 0);
        break;
    case _start_menu_string_leftshoulder:
        result = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 1);
        break;
    case _start_menu_string_rightshoulder:
        result = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 2);
        break;
    case _string_id_body:
        result = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 3);
        break;
    }
    return result;
}

bool get_model_customization_selection_name(c_gui_screen_widget *screen, long datasource_name,
    long selection, long column_name, long *value)
{
    bool success = false;
    c_gui_data *data = screen->find_data(datasource_name, 0);
    if (data) {
        for (long element_handle = data->get_first_element_handle(); element_handle != -1;
            element_handle = data->get_next_element_handle(element_handle)) {
            long selection_index = -1;
            if (data->get_integer_value(element_handle, _string_id_value, &selection_index) && selection_index == selection) {
                if (data->get_string_id_value(element_handle, column_name, value))
                    success = true;
                break;
            }
        }
    }
    return success;
}

bool get_current_model_selection_area_and_item_index(c_gui_screen_widget *screen, long *area, long *item)
{
    bool success = false;
    c_gui_list_widget *list = (c_gui_list_widget *)screen->get_child_widget(_gui_list_widget, _start_menu_string_start_menu_items);
    c_gui_widget *focused = screen->get_focused_widget();
    if (list && focused)
    {
        c_gui_list_widget *parent = gui_widget_get_parent_list_widget(focused);
        if (list->has_active_submenu() && parent && parent->is_submenu())
        {
            *area = parent->m_name;
            *item = parent->m_focused_item_index;
            success = true;
        }
        else
        {
            c_gui_data *data = list->get_data();
            long value = -1;
            if (data && data->get_string_id_value(list->get_focused_element_handle(), _string_id_name, area))
            {
                unsigned int controller = ((c_gui_widget *)screen)->get_any_responding_controller();
                if (controller <= 3 && controller_get((e_controller_index)controller)->in_use())
                {
                    c_player_profile_interface *profile = controller_get((e_controller_index)controller)->get_player_profile_interface();
                    long current = get_current_model_customization_value(profile, *area);
                    c_gui_data *parts = screen->find_data(*area, 0);
                    if (parts)
                    {
                        for (long element = parts->get_first_element_handle(); element != -1;
                            element = parts->get_next_element_handle(element))
                        {
                            long part_value = -1;
                            if (parts->get_integer_value(element, _string_id_value, &part_value) && part_value == current)
                            {
                                *item = element;
                                success = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return success;
}

bool parse_xml_part_description(void *widget, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    c_gui_screen_widget *screen = (c_gui_screen_widget *)widget;
    long area;
    long item;
    if (screen != 0 && get_current_model_selection_area_and_item_index(screen, &area, &item))
    {
        for (long index = 0; index < screen->m_datasource_count; ++index)
        {
            if (screen->m_datasource[index]->get_name() == area)
            {
                c_gui_data *data = screen->m_datasource[index];
                if (data != 0 && data->get_string_id_value(item, _string_id_description, &item) && item != -1 && item != 0)
                {
                    c_static_wchar_string<1024> text;
                    if (screen->get_string_by_string_id(item, &text))
                    {
                        text.copy_to(buffer, buffer_length);
#if !defined(_XBOX) || defined(__clang__)
                        if (modern_armory_setting_enabled())
                            ustrnzcat(buffer, L"\r\n\r\nLB/RB slot    Left/Right change    Y default    X random", buffer_length);
#endif
                        success = true;
                    }
                }
                break;
            }
        }
    }
    return success;
}

bool parse_xml_part_count_current(void *widget, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    long area;
    long item;
    if (widget != 0 && get_current_model_selection_area_and_item_index((c_gui_screen_widget *)widget, &area, &item))
    {
        c_static_wchar_string<256> text;
        text.print(L"%d", item + 1);
        unsigned int length = buffer_length;
        if (length > 256)
            length = 256;
        ustrnzcpy(buffer, text.m_string, length);
        success = true;
    }
    return success;
}

void c_start_menu_settings_appearance_model::submenu_invoked(c_gui_list_widget *list_widget)
{
    e_controller_index controller_index = this->get_any_responding_controller();
    if ((unsigned int)controller_index > 3)
        return;
    if (!controller_get(controller_index)->in_use())
        return;
    c_player_profile_interface *profile = controller_get(controller_index)->get_player_profile_interface();
    long value;
    switch (list_widget->m_name)
    {
    case _start_menu_string_model:
        value = profile->get_player_model_choice();
        break;
    case _string_id_body:
        value = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 3);
        break;
    case _start_menu_string_helmet:
        value = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 0);
        break;
    case _start_menu_string_leftshoulder:
        value = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 1);
        break;
    case _start_menu_string_rightshoulder:
        value = profile->get_model_customization_selection((e_player_model_choice)profile->get_player_model_choice(), 2);
        break;
    default:
        return;
    }
    if (value != -1)
        list_widget->set_focused_datasource_element_from_value(_string_id_value, value, false);
}

bool parse_xml_part_count_total(void *widget, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    c_gui_screen_widget *screen = (c_gui_screen_widget *)widget;
    long item;
    long area;
    if (screen != 0 && get_current_model_selection_area_and_item_index(screen, &area, &item))
    {
        for (long index = 0; index < screen->m_datasource_count; ++index)
        {
            if (screen->m_datasource[index]->get_name() == area)
            {
                c_gui_data *data = screen->m_datasource[index];
                if (data != 0)
                {
                    c_static_wchar_string<256> text;
                    text.print(L"%d", data->get_current_item_count());
                    unsigned int length = buffer_length;
                    if (length > 256)
                        length = 256;
                    ustrnzcpy(buffer, text.m_string, length);
                    success = true;
                }
                break;
            }
        }
    }
    return success;
}

#if !defined(_XBOX) || defined(__clang__)
// ---- PC: Modern Armory, drawn as one screen ----
//
// With the setting on, the window manager draws this pane as one screen of its own (modern_armory_screen_render_begin
// and _end, user_interface_window_manager.cpp): a backdrop over the start menu, the Spartan (the pane's model widget,
// its only widget drawn), and over it the armory's panels, made here each update from the pane's own lists and data.
// Halo 3's lists keep the focus and the input: the slot rail is its sidebar, the piece list its submenu.
#include "text/font_id_types.h"
#include "text/draw_string.h"
#include "text/draw_string_types.h"
#include "text/rasterizer_draw_string_types.h"
#include "text/font_cache_types.h"
#include "rasterizer/rasterizer_dx9_dynamic_geometry.h"
#include "game/network_player_colors.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_quad.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "rasterizer/xenon/rasterizer_xenon_d3d.h"
#include "rasterizer/xenon/rasterizer_xenon_resource.h"
#include "rasterizer/xenon/d3dx_texture.h"
#include "render/render_texture_camera_globals.h"
#include <stdlib.h>

enum e_bitmap_type { _bitmap_type_2d = 0 };
// the host's data folder (data/ui/armory_background.jpg)
extern "C" unsigned int port_storage_data_read(const char *name, void *buffer, unsigned int capacity, unsigned int *size);

namespace {

const long k_armory_slots = 8; // 5 armor slots, 3 colours
const long k_armory_pieces = 32;
const long k_armory_piece_rows = 8;

struct s_armory_row
{
    wchar_t label[40];
    wchar_t value[40];
    bool focused;
    bool equipped;
    bool locked;
    unsigned long swatch; // a colour row's colour
};

struct s_armory_view
{
    bool valid;
    bool pieces_active;
    long slot_count;
    s_armory_row slots[k_armory_slots];
    long piece_count;
    long piece_first;
    long piece_kind; // the focused slot, for the pieces' icons: 0 helmet .. 4 armor type
    s_armory_row pieces[k_armory_pieces];
    wchar_t player[20];
    wchar_t player_line[40];
    wchar_t detail_title[80];
    long detail_status; // 0 equipped, 1 can be worn, 2 locked
    wchar_t detail_text[512];
    unsigned long colors[2];
    long color_index[2];
    long visor_index; // [display] visor_color
    long color_row; // the colour row in focus (0 primary, 1 secondary, 2 visor), -1 none
};

s_armory_view g_armory_views[2];
volatile long g_armory_view_sequence = 0;

const wchar_t *const k_armory_color_names[] = {
    L"Steel", L"Silver", L"White", L"Red", L"Mauve", L"Salmon", L"Orange", L"Coral", L"Peach", L"Gold",
    L"Yellow", L"Pale", L"Sage", L"Green", L"Olive", L"Teal", L"Aqua", L"Cyan", L"Blue", L"Cobalt",
    L"Sapphire", L"Violet", L"Orchid", L"Lavender", L"Crimson", L"Ruby Wine", L"Pink", L"Brown", L"Tan", L"Khaki" };

void armory_copy(wchar_t *out, long capacity, const wchar_t *in, bool upper)
{
    long i = 0;
    for (; in && in[i] && i < capacity - 1; i++)
    {
        wchar_t c = in[i];
        if (upper && c >= L'a' && c <= L'z')
            c = (wchar_t)(c - 32);
        out[i] = c;
    }
    out[i] = 0;
}

void armory_append(wchar_t *out, long capacity, const wchar_t *in, bool upper)
{
    long length = 0;
    while (out[length] && length < capacity - 1)
        length++;
    armory_copy(out + length, capacity - length, in, upper);
}

void armory_string(c_gui_screen_widget *screen, long string_id, wchar_t *out, long capacity, bool upper)
{
    out[0] = 0;
    c_static_wchar_string<1024> text;
    if (string_id != -1 && screen->get_string_by_string_id(string_id, &text))
        armory_copy(out, capacity, text.m_string, upper);
}

const wchar_t *armory_slot_label(long area)
{
    switch (area)
    {
    case _start_menu_string_helmet: return L"HELMET";
    case _start_menu_string_leftshoulder: return L"LEFT SHOULDER";
    case _start_menu_string_rightshoulder: return L"RIGHT SHOULDER";
    case _string_id_body: return L"CHEST";
    case _start_menu_string_model: return L"ARMOR TYPE";
    }
    return L"";
}

unsigned long armory_pack(const real_rgb_color &c)
{
    long r = (long)(PIN(c.red, 0.0f, 1.0f) * 255.0f + 0.5f);
    long g = (long)(PIN(c.green, 0.0f, 1.0f) * 255.0f + 0.5f);
    long b = (long)(PIN(c.blue, 0.0f, 1.0f) * 255.0f + 0.5f);
    return 0xff000000u | ((unsigned long)r << 16) | ((unsigned long)g << 8) | (unsigned long)b;
}

} // namespace

// The armory's look of the pane, made on the UI's update (the render thread draws the last one made).
void modern_armory_view_update(c_gui_screen_widget *screen)
{
    s_armory_view &v = g_armory_views[(g_armory_view_sequence + 1) & 1];
    memset(&v, 0, sizeof(v));
    const long controller = ((c_gui_widget *)screen)->get_any_responding_controller();
    if ((unsigned long)controller > 3 || !controller_get((e_controller_index)controller)->in_use())
        return;
    c_player_profile_interface *profile = controller_get((e_controller_index)controller)->get_player_profile_interface();
    armory_copy(v.player, NUMBEROF(v.player), controller_get((e_controller_index)controller)->get_display_name(), false);
    c_gui_list_widget *sidebar = (c_gui_list_widget *)screen->get_child_widget(_gui_list_widget, _start_menu_string_start_menu_items);
    if (!sidebar)
        return;
    long focus_area = -1, focus_item = -1;
    get_current_model_selection_area_and_item_index(screen, &focus_area, &focus_item);
    v.pieces_active = sidebar->has_active_submenu();

    // the slot rail
    static const long k_order[5] = { _start_menu_string_helmet, _start_menu_string_leftshoulder,
        _start_menu_string_rightshoulder, _string_id_body, _start_menu_string_model };
    for (long i = 0; i < 5; i++)
    {
        const long area = k_order[i];
        s_armory_row &row = v.slots[v.slot_count++];
        armory_copy(row.label, NUMBEROF(row.label), armory_slot_label(area), false);
        const long current = get_current_model_customization_value(profile, area);
        long name = -1;
        if (get_model_customization_selection_name(screen, area, current, _string_id_name, &name))
            armory_string(screen, name, row.value, NUMBEROF(row.value), false);
        else if (area == _start_menu_string_model)
            armory_copy(row.value, NUMBEROF(row.value), current == 1 ? L"Elite" : L"Spartan", false);
        row.focused = area == focus_area && g_modern_armory_color_row < 0;
        if (area == focus_area)
            v.piece_kind = i;
    }
    // the colour rows: Primary and Secondary (the profile's) and Visor (this PC's)
    if (v.pieces_active)
        g_modern_armory_color_row = -1;
    const long color_row = g_modern_armory_color_row;
    v.color_row = color_row;
    v.visor_index = modern_armory_visor_color();
    const long worn[2] = { (long)profile->get_primary_change_color(), (long)profile->get_secondary_change_color() };
    static const wchar_t *const k_color_rows[3] = { L"PRIMARY COLOR", L"SECONDARY COLOR", L"VISOR COLOR" };
    for (long i = 0; i < 3; i++)
    {
        s_armory_row &row = v.slots[v.slot_count++];
        armory_copy(row.label, NUMBEROF(row.label), k_color_rows[i], false);
        const wchar_t *name = i == 2 ? k_visor_color_names[v.visor_index] :
            (unsigned long)worn[i] < NUMBEROF(k_armory_color_names) ? k_armory_color_names[worn[i]] : L"";
        armory_copy(row.value, NUMBEROF(row.value), name, false);
        row.focused = color_row == i;
    }
    if (color_row >= 0)
    {
        // the colours to choose from, in the piece list's place
        const long count = color_row == 2 ? k_visor_color_count : (long)NUMBEROF(k_armory_color_names);
        const long current = color_row == 2 ? v.visor_index : worn[color_row];
        v.piece_kind = 5;
        for (long i = 0; i < count && v.piece_count < k_armory_pieces; i++)
        {
            s_armory_row &row = v.pieces[v.piece_count++];
            armory_copy(row.label, NUMBEROF(row.label), color_row == 2 ? k_visor_color_names[i] : k_armory_color_names[i], true);
            row.equipped = row.focused = i == current;
            if (color_row == 2)
            {
                real_rgb_color rgb;
                rgb.red = k_visor_color_rgb[i][0];
                rgb.green = k_visor_color_rgb[i][1];
                rgb.blue = k_visor_color_rgb[i][2];
                row.swatch = armory_pack(rgb);
            }
            else
            {
                char indices[3] = { (char)i, (char)i, (char)i };
                real_rgb_color rgb[3];
                memset(rgb, 0, sizeof(rgb));
                network_get_player_colors(_game_team_none, false, (const c_enum<e_player_color_index, char, -1, 32> *)indices, rgb);
                row.swatch = armory_pack(rgb[0]);
            }
        }
        if (current >= k_armory_piece_rows)
            v.piece_first = MIN(current - k_armory_piece_rows / 2, count - k_armory_piece_rows);
        armory_copy(v.detail_title, NUMBEROF(v.detail_title), k_color_rows[color_row], false);
        armory_append(v.detail_title, NUMBEROF(v.detail_title), L": ", false);
        armory_append(v.detail_title, NUMBEROF(v.detail_title), v.slots[5 + color_row].value, true);
        armory_copy(v.detail_text, NUMBEROF(v.detail_text), color_row == 2 ?
            L"Left/Right changes the visor's colour (also LT/RT). It is kept on this PC; other players see their own." :
            L"Left/Right changes the colour, worn at once and saved to your profile. Up/Down picks another row.", false);
    }

    // the piece list: the focused slot's pieces
    const long current = get_current_model_customization_value(profile, focus_area);
    c_gui_data *parts = color_row < 0 && focus_area != -1 ? screen->find_data(focus_area, 0) : 0;
    long focused_piece = -1;
    if (parts)
    {
        for (long element = parts->get_first_element_handle(); element != -1 && v.piece_count < k_armory_pieces;
            element = parts->get_next_element_handle(element))
        {
            long value = -1, name = -1;
            parts->get_integer_value(element, _string_id_value, &value);
            parts->get_string_id_value(element, _string_id_name, &name);
            s_armory_row &row = v.pieces[v.piece_count];
            armory_string(screen, name, row.label, NUMBEROF(row.label), true);
            row.locked = name == _string_id_locked;
            row.equipped = value == current;
            row.focused = element == focus_item;
            if (row.focused)
            {
                focused_piece = v.piece_count;
                long description = -1;
                if (parts->get_string_id_value(element, _string_id_description, &description))
                    armory_string(screen, description, v.detail_text, NUMBEROF(v.detail_text), false);
            }
            v.piece_count++;
        }
    }
    else if (color_row < 0 && focus_area == _start_menu_string_model)
    {
        static const wchar_t *const k_models[2] = { L"SPARTAN", L"ELITE" };
        for (long i = 0; i < 2; i++)
        {
            s_armory_row &row = v.pieces[v.piece_count++];
            armory_copy(row.label, NUMBEROF(row.label), k_models[i], false);
            row.equipped = i == current;
            row.focused = i == focus_item;
            if (row.focused)
                focused_piece = i;
        }
    }
    if (focused_piece >= k_armory_piece_rows)
        v.piece_first = focused_piece - k_armory_piece_rows + 1;
    if (v.piece_first > v.piece_count - k_armory_piece_rows)
        v.piece_first = MAX(0, v.piece_count - k_armory_piece_rows);

    // selection details
    if (color_row < 0)
        armory_copy(v.detail_title, NUMBEROF(v.detail_title), armory_slot_label(focus_area), false);
    if (focused_piece >= 0)
    {
        armory_append(v.detail_title, NUMBEROF(v.detail_title), L": ", false);
        armory_append(v.detail_title, NUMBEROF(v.detail_title), v.pieces[focused_piece].label, true);
        v.detail_status = v.pieces[focused_piece].equipped ? 0 : v.pieces[focused_piece].locked ? 2 : 1;
    }

    // colors, as the preview wears them
    c_gui_model_widget *model = modern_armory_model(screen);
    if (model)
    {
        const s_player_appearance *appearance = model->get_player_appearance();
        real_rgb_color colors[3];
        memset(colors, 0, sizeof(colors));
        network_get_player_colors(_game_team_none, false, (const c_enum<e_player_color_index, char, -1, 32> *)&appearance->primary_color, colors);
        for (long i = 0; i < 2; i++)
        {
            v.colors[i] = armory_pack(colors[i]);
            v.color_index[i] = i == 0 ? appearance->primary_color : appearance->secondary_color;
        }
    }
    v.valid = true;
    g_armory_view_sequence++;
}

namespace {

// Drawing, in the reference's 1344 x 756 layout, scaled and centred into the window.
struct s_armory_canvas
{
    float x, y, scale, text_scale;
};

void armory_rect(const s_armory_canvas &c, float x0, float y0, float x1, float y1, unsigned long color)
{
    point2d points[4];
    points[0].x = (short)(c.x + x0 * c.scale); points[0].y = (short)(c.y + y0 * c.scale);
    points[1].x = (short)(c.x + x1 * c.scale); points[1].y = (short)(c.y + y0 * c.scale);
    points[2].x = (short)(c.x + x1 * c.scale); points[2].y = (short)(c.y + y1 * c.scale);
    points[3].x = (short)(c.x + x0 * c.scale); points[3].y = (short)(c.y + y1 * c.scale);
    rasterizer_quad_screenspace(points, color, NULL, 0, false);
}

void armory_quad(const s_armory_canvas &c, const float (&xy)[8], unsigned long color)
{
    point2d points[4];
    for (long i = 0; i < 4; i++)
    {
        points[i].x = (short)(c.x + xy[i * 2] * c.scale);
        points[i].y = (short)(c.y + xy[i * 2 + 1] * c.scale);
    }
    rasterizer_quad_screenspace(points, color, NULL, 0, false);
}

void armory_frame(const s_armory_canvas &c, float x0, float y0, float x1, float y1, float width, unsigned long color)
{
    armory_rect(c, x0, y0, x1, y0 + width, color);
    armory_rect(c, x0, y1 - width, x1, y1, color);
    armory_rect(c, x0, y0, x0 + width, y1, color);
    armory_rect(c, x1 - width, y0, x1, y1, color);
}

void armory_disc(const s_armory_canvas &c, float cx, float cy, float rx, float ry, unsigned long color)
{
    const long k_segments = 20;
    for (long i = 0; i < k_segments; i++)
    {
        const float a0 = 6.2831853f * (float)i / k_segments, a1 = 6.2831853f * (float)(i + 1) / k_segments;
        const float xy[8] = { cx, cy, cx + rx * (float)cos(a0), cy + ry * (float)sin(a0),
            cx + rx * (float)cos(a1), cy + ry * (float)sin(a1), cx, cy };
        armory_quad(c, xy, color);
    }
}

void armory_ring(const s_armory_canvas &c, float cx, float cy, float rx, float ry, float width, unsigned long color, float gap)
{
    const long k_segments = 64;
    for (long i = 0; i < k_segments; i++)
    {
        const float a0 = 6.2831853f * (float)i / k_segments, a1 = 6.2831853f * (float)(i + 1) / k_segments;
        if (gap > 0.0f && (float)sin((a0 + a1) * 0.5f) > 1.0f - gap)
            continue; // an opening at the front, as in the reference
        const float xy[8] = { cx + rx * (float)cos(a0), cy + ry * (float)sin(a0), cx + rx * (float)cos(a1), cy + ry * (float)sin(a1),
            cx + (rx - width) * (float)cos(a1), cy + (ry - width * 0.3f) * (float)sin(a1),
            cx + (rx - width) * (float)cos(a0), cy + (ry - width * 0.3f) * (float)sin(a0) };
        armory_quad(c, xy, color);
    }
}

void armory_text(const s_armory_canvas &c, float x0, float y0, float x1, float y1, e_font_id font, unsigned long color,
    e_text_justification justification, const wchar_t *text, bool wrap, float size)
{
    if (!text || !text[0])
        return;
    c_rasterizer_draw_string draw;
    c_font_cache cache;
    draw.set_font(font);
    draw.m_justification = justification;
    draw.m_flags.set(c_draw_string::_text_flag_wrap_horizontally, wrap);
    draw.set_scale(size * c.text_scale);
    real_argb_color fill, shadow;
    fill.alpha = (float)((color >> 24) & 0xff) / 255.0f;
    fill.red = (float)((color >> 16) & 0xff) / 255.0f;
    fill.green = (float)((color >> 8) & 0xff) / 255.0f;
    fill.blue = (float)(color & 0xff) / 255.0f;
    shadow.alpha = fill.alpha * 0.6f;
    shadow.red = shadow.green = shadow.blue = 0.0f;
    draw.set_color_deprecated(&fill, false);
    draw.set_shadow_color(&shadow);
    rectangle2d bounds;
    bounds.x0 = (short)(c.x + x0 * c.scale);
    bounds.y0 = (short)(c.y + y0 * c.scale);
    bounds.x1 = (short)(c.x + x1 * c.scale);
    bounds.y1 = (short)(c.y + y1 * c.scale);
    draw.set_bounds(&bounds);
    draw.c_draw_string::draw(&cache, text);
}

// the reference's colours
const unsigned long k_armory_panel = 0xc0101c26;
const unsigned long k_armory_panel_lit = 0xe0163448;
const unsigned long k_armory_edge = 0xff2a5568;
const unsigned long k_armory_edge_lit = 0xff5cc8f0;
const unsigned long k_armory_heading = 0xffa9d6ea;
const unsigned long k_armory_text = 0xffe6eef3;
const unsigned long k_armory_dim = 0xff9fb3be;

void armory_helmet_icon(const s_armory_canvas &c, float cx, float cy, unsigned long color)
{
    armory_disc(c, cx, cy, 15.0f, 16.0f, color);
    armory_rect(c, cx - 10.0f, cy + 8.0f, cx + 10.0f, cy + 15.0f, color);
    armory_rect(c, cx - 11.0f, cy - 3.0f, cx + 11.0f, cy + 4.0f, 0xff0e1820); // the visor
}

// A piece's icon by its slot: 0 helmet, 1 left shoulder, 2 right shoulder, 3 chest, 4 armor type (a whole Spartan).
void armory_piece_icon(const s_armory_canvas &c, long kind, float cx, float cy, unsigned long color)
{
    const unsigned long k_cut = 0xff0e1820;
    switch (kind)
    {
    case 1:
    case 2:
    {
        // a pauldron: a rounded cap over a plate that narrows toward the arm
        const float s = kind == 1 ? 1.0f : -1.0f;
        armory_disc(c, cx, cy - 4.0f, 16.0f, 11.0f, color);
        const float plate[8] = { cx - 16.0f * s, cy - 4.0f, cx + 16.0f * s, cy - 4.0f, cx + 9.0f * s, cy + 15.0f, cx - 12.0f * s, cy + 12.0f };
        armory_quad(c, plate, color);
        const float seam[8] = { cx - 14.0f * s, cy + 2.0f, cx + 14.0f * s, cy + 2.0f, cx + 14.0f * s, cy + 4.0f, cx - 14.0f * s, cy + 4.0f };
        armory_quad(c, seam, k_cut);
        break;
    }
    case 3:
    {
        // a chest plate: wide at the shoulders, narrow at the waist, split down the middle
        const float plate[8] = { cx - 17.0f, cy - 14.0f, cx + 17.0f, cy - 14.0f, cx + 10.0f, cy + 15.0f, cx - 10.0f, cy + 15.0f };
        armory_quad(c, plate, color);
        const float neck[8] = { cx - 6.0f, cy - 14.0f, cx + 6.0f, cy - 14.0f, cx + 3.0f, cy - 8.0f, cx - 3.0f, cy - 8.0f };
        armory_quad(c, neck, k_cut);
        armory_rect(c, cx - 1.0f, cy - 7.0f, cx + 1.0f, cy + 15.0f, k_cut);
        armory_rect(c, cx - 13.0f, cy + 1.0f, cx + 13.0f, cy + 3.0f, k_cut);
        break;
    }
    case 4:
    {
        // a whole Spartan: head, torso, arms and legs
        armory_disc(c, cx, cy - 13.0f, 5.5f, 6.0f, color);
        const float torso[8] = { cx - 9.0f, cy - 6.0f, cx + 9.0f, cy - 6.0f, cx + 6.0f, cy + 5.0f, cx - 6.0f, cy + 5.0f };
        armory_quad(c, torso, color);
        armory_rect(c, cx - 13.0f, cy - 5.0f, cx - 10.0f, cy + 5.0f, color);
        armory_rect(c, cx + 10.0f, cy - 5.0f, cx + 13.0f, cy + 5.0f, color);
        armory_rect(c, cx - 6.0f, cy + 6.0f, cx - 1.5f, cy + 18.0f, color);
        armory_rect(c, cx + 1.5f, cy + 6.0f, cx + 6.0f, cy + 18.0f, color);
        break;
    }
    default:
        armory_helmet_icon(c, cx, cy, color);
        break;
    }
}

void armory_lock_icon(const s_armory_canvas &c, float x, float y, unsigned long color)
{
    armory_rect(c, x, y + 6.0f, x + 12.0f, y + 15.0f, color);
    armory_frame(c, x + 2.0f, y, x + 10.0f, y + 8.0f, 2.0f, color);
}

void armory_button(const s_armory_canvas &c, float x, float y, unsigned long color, const wchar_t *letter)
{
    armory_disc(c, x + 11.0f, y + 11.0f, 11.0f, 11.0f, 0xff0b1218);
    armory_ring(c, x + 11.0f, y + 11.0f, 11.0f, 11.0f, 2.5f, color, 0.0f);
    armory_text(c, x, y + 2.0f, x + 22.0f, y + 22.0f, _body_text_font, color, _text_justification_center, letter, false, 0.8f);
}

// The backdrop's colour at a height of the layout (RGB): dark steel, lighter toward the floor.
unsigned long armory_backdrop(float y)
{
    const float t = PIN((y + 40.0f) / 840.0f, 0.0f, 1.0f);
    const float k = t < 0.72f ? 1.0f - t * 0.55f : 0.6f + (t - 0.72f) * 0.9f;
    return ((unsigned long)(20 * k) << 16) | ((unsigned long)(28 * k) << 8) | (unsigned long)(36 * k);
}

void armory_draw(const s_armory_canvas &c, const s_armory_view &v)
{

    // header
    armory_rect(c, 55, 28, 1003, 84, 0xd0122a38);
    armory_frame(c, 55, 28, 1003, 84, 1.5f, k_armory_edge);
    const float notch[8] = { 975, 84, 1003, 56, 1003, 84, 975, 84 };
    armory_quad(c, notch, 0xff0c141a);
    armory_text(c, 72, 36, 990, 82, _title_font, k_armory_heading, _text_justification_left, L"ARMORY // SPARTAN PERMUTATIONS", false, 1.15f);
    armory_rect(c, 1012, 28, 1288, 84, 0xd0122a38);
    armory_frame(c, 1012, 28, 1288, 84, 1.5f, k_armory_edge);
    armory_disc(c, 1046, 56, 17, 19, 0xff6f8a96);
    armory_disc(c, 1046, 56, 9, 10, 0xff16242c);
    armory_text(c, 1074, 34, 1284, 58, _body_text_font, k_armory_text, _text_justification_left, v.player, false, 1.0f);
    armory_text(c, 1074, 58, 1284, 82, _body_text_font, k_armory_dim, _text_justification_left, v.slots[4].value, false, 0.85f);

    // armor customization: the slot rail and the piece list
    armory_text(c, 70, 130, 520, 160, _body_text_font, k_armory_heading, _text_justification_left, L"ARMOR CUSTOMIZATION", false, 1.0f);
    armory_rect(c, 70, 163, 520, 164.5f, 0x803e6f86);
    for (long i = 0; i < v.slot_count; i++)
    {
        const s_armory_row &row = v.slots[i];
        const float y = 172.0f + i * 52.0f + (i >= 5 ? 8.0f : 0.0f); // the colour rows a little apart
        const bool lit = row.focused && !v.pieces_active;
        armory_rect(c, 70, y, 317, y + 47, row.focused ? k_armory_panel_lit : k_armory_panel);
        if (row.focused)
        {
            armory_frame(c, 68, y - 2, 319, y + 49, 1.0f, lit ? 0x705cc8f0 : 0x405cc8f0);
            armory_frame(c, 70, y, 317, y + 47, 2.0f, lit ? k_armory_edge_lit : 0xff3f8aa8);
        }
        else
            armory_frame(c, 70, y, 317, y + 47, 1.0f, k_armory_edge);
        armory_text(c, 82, y + 2, 312, y + 25, _body_text_font, k_armory_text, _text_justification_left, row.label, false, 0.95f);
        armory_text(c, 82, y + 23, 312, y + 46, _body_text_font, k_armory_dim, _text_justification_left, row.value, false, 0.82f);
    }
    const long rows = MIN(v.piece_count - v.piece_first, k_armory_piece_rows);
    for (long r = 0; r < rows; r++)
    {
        const s_armory_row &row = v.pieces[v.piece_first + r];
        const float y = 172.0f + r * 62.0f;
        const bool lit = row.focused && (v.pieces_active || v.color_row >= 0);
        armory_rect(c, 332, y, 520, y + 56, lit || row.equipped ? k_armory_panel_lit : k_armory_panel);
        if (lit)
        {
            armory_frame(c, 330, y - 2, 522, y + 58, 1.0f, 0x705cc8f0);
            armory_frame(c, 332, y, 520, y + 56, 2.0f, k_armory_edge_lit);
        }
        else
            armory_frame(c, 332, y, 520, y + 56, 1.0f, row.equipped ? 0xff3f8aa8 : k_armory_edge);
        if (v.color_row >= 0)
        {
            armory_rect(c, 343, y + 11, 377, y + 45, 0xffd0d8dc);
            armory_rect(c, 345, y + 13, 375, y + 43, row.swatch);
        }
        else
            armory_piece_icon(c, v.piece_kind, 360, y + 27, row.locked ? 0xff7d8b93 : 0xffd9e4ea);
        armory_text(c, 389, y + 14, 505, y + 46, _body_text_font, row.locked ? k_armory_dim : k_armory_text, _text_justification_left,
            row.label, false, 1.0f);
        if (row.equipped)
        {
            const float corner[8] = { 490, y, 520, y, 520, y + 30, 520, y + 30 };
            armory_quad(c, corner, k_armory_edge_lit);
            const float tick_a[8] = { 503, y + 10, 506, y + 13, 504, y + 15, 501, y + 12 };
            const float tick_b[8] = { 504, y + 15, 513, y + 5, 515, y + 7, 506, y + 17 };
            armory_quad(c, tick_a, 0xff0b1218);
            armory_quad(c, tick_b, 0xff0b1218);
        }
        else if (row.locked)
            armory_lock_icon(c, 500, y + 6, 0xffaebcc4);
    }

    // the Spartan's stand
    armory_ring(c, 672, 618, 140, 24, 3.0f, 0xc05cc8f0, 0.04f);
    armory_ring(c, 672, 618, 150, 27, 1.0f, 0x505cc8f0, 0.0f);

    // selection details
    armory_text(c, 1014, 130, 1290, 160, _body_text_font, k_armory_heading, _text_justification_left, L"SELECTION DETAILS", false, 1.0f);
    armory_rect(c, 1014, 163, 1273, 164.5f, 0x803e6f86);
    armory_text(c, 1024, 172, 1290, 200, _body_text_font, k_armory_text, _text_justification_left, v.detail_title, false, 1.0f);
    static const wchar_t *const k_status[3] = { L"EQUIPPED", L"AVAILABLE", L"LOCKED" };
    static const unsigned long k_status_color[3] = { 0xff8fd16a, 0xff5cc8f0, 0xffe0705a };
    armory_text(c, 1024, 198, 1090, 222, _body_text_font, k_armory_dim, _text_justification_left, L"Status:", false, 0.85f);
    armory_text(c, 1086, 198, 1290, 222, _body_text_font, k_status_color[PIN(v.detail_status, 0, 2)], _text_justification_left,
        k_status[PIN(v.detail_status, 0, 2)], false, 0.85f);
    armory_text(c, 1024, 230, 1276, 440, _body_text_font, k_armory_text, _text_justification_left, v.detail_text, true, 0.72f);
    static const wchar_t *const k_color_labels[3] = { L"PRIMARY COLOR", L"SECONDARY COLOR", L"VISOR COLOR" };
    for (long i = 0; i < 3; i++)
    {
        const float y = 450.0f + i * 58.0f;
        armory_rect(c, 1014, y, 1273, y + 52, v.color_row == i ? k_armory_panel_lit : k_armory_panel);
        armory_frame(c, 1014, y, 1273, y + 52, v.color_row == i ? 2.0f : 1.0f, v.color_row == i ? k_armory_edge_lit : k_armory_edge);
        armory_text(c, 1026, y + 4, 1220, y + 28, _body_text_font, k_armory_heading, _text_justification_left, k_color_labels[i], false, 0.95f);
        const long visor = PIN(v.visor_index, 0, k_visor_color_count - 1);
        const wchar_t *name = k_visor_color_names[visor];
        real_rgb_color visor_rgb;
        visor_rgb.red = k_visor_color_rgb[visor][0];
        visor_rgb.green = k_visor_color_rgb[visor][1];
        visor_rgb.blue = k_visor_color_rgb[visor][2];
        unsigned long swatch = armory_pack(visor_rgb);
        if (i < 2)
        {
            name = (unsigned long)v.color_index[i] < NUMBEROF(k_armory_color_names) ? k_armory_color_names[v.color_index[i]] : L"";
            swatch = v.colors[i];
        }
        armory_text(c, 1026, y + 27, 1220, y + 50, _body_text_font, k_armory_dim, _text_justification_left, name, false, 0.85f);
        armory_rect(c, 1226, y + 8, 1264, y + 44, 0xffd0d8dc);
        armory_rect(c, 1228, y + 10, 1262, y + 42, swatch);
        if (i == 2)
        {
            // the visor's shine: a lighter band over its colour
            visor_rgb.red = 1.0f - (1.0f - visor_rgb.red) * 0.4f;
            visor_rgb.green = 1.0f - (1.0f - visor_rgb.green) * 0.4f;
            visor_rgb.blue = 1.0f - (1.0f - visor_rgb.blue) * 0.4f;
            armory_rect(c, 1228, y + 10, 1262, y + 22, armory_pack(visor_rgb));
            armory_text(c, 1100, y + 27, 1220, y + 50, _body_text_font, k_armory_dim, _text_justification_right, L"LT / RT", false, 0.75f);
        }
    }

    // navigation
    armory_rect(c, 0, 700, 1344, 701, 0x403e6f86);
    armory_text(c, 70, 712, 220, 740, _body_text_font, k_armory_heading, _text_justification_left, L"NAVIGATION", false, 1.0f);
    struct s_hint { unsigned long color; const wchar_t *button; const wchar_t *label; float width; };
    static const s_hint k_hints[] = {
        { 0xff7cc45a, L"A", L"EQUIP", 98 },
        { 0xffc8d2d8, L"LB", L"RB  SLOT", 130 },
        { 0xffc8d2d8, L"RS", L"ROTATE / ZOOM", 190 },
        { 0xffc8d2d8, L"LT", L"RT  VISOR", 130 },
        { 0xffe0c040, L"Y", L"DEFAULT", 118 },
        { 0xff5aa0e0, L"X", L"RANDOM", 112 },
        { 0xffe0584a, L"B", L"BACK", 90 } };
    float x = 236.0f;
    for (long i = 0; i < (long)NUMBEROF(k_hints); i++)
    {
        armory_button(c, x, 714, k_hints[i].color, k_hints[i].button);
        armory_text(c, x + 30, 714, x + k_hints[i].width + 30, 740, _body_text_font, k_armory_text, _text_justification_left, k_hints[i].label, false, 0.9f);
        x += k_hints[i].width + 30.0f;
        if (i + 1 < (long)NUMBEROF(k_hints))
            armory_rect(c, x - 14, 716, x - 13, 738, 0x80a9d6ea);
    }
}

s_armory_canvas armory_canvas(const rectangle2d *window_bounds)
{
    const float w = (float)(window_bounds->x1 - window_bounds->x0), h = (float)(window_bounds->y1 - window_bounds->y0);
    s_armory_canvas c;
    c.scale = MIN(w / 1344.0f, h / 756.0f);
    c.x = (float)window_bounds->x0 + (w - 1344.0f * c.scale) * 0.5f;
    c.y = (float)window_bounds->y0 + (h - 756.0f * c.scale) * 0.5f;
    c.text_scale = c.scale * 756.0f / 640.0f * 0.85f;
    return c;
}

// The hangar picture, data/ui/armory_background.jpg in the data folder: loaded once, drawn over the whole window.
bool g_armory_object_only = false;
} // namespace
extern "C" { bool g_modern_armory_texture_camera = false; long g_modern_armory_object_index = -1; }
namespace {
long g_armory_background_state = 0; // 0 not tried, 1 loaded, -1 none
c_rasterizer_texture_ref g_armory_background;

bool armory_background_load()
{
    const unsigned int k_capacity = 8u << 20;
    void *file = malloc(k_capacity);
    unsigned int size = 0;
    bool loaded = false;
    if (file && port_storage_data_read("ui/armory_background.jpg", file, k_capacity, &size) == 0 && size > 0)
    {
        s_gui_custom_bitmap_storage_xenon_image_info info;
        if (D3DXGetImageInfoFromFileInMemory(file, size, &info) >= 0 && info.width > 0 && info.height > 0 &&
            info.width <= 4096 && info.height <= 4096)
        {
            const unsigned long format = c_rasterizer::bitmap_format_to_hardware_format(11, true, false, false);
            g_armory_background = c_rasterizer_texture_ref::allocate((long)info.width, (long)info.height, 1, (long)format, 0, false,
                _bitmap_type_2d, false, 0);
            if (g_armory_background.valid())
            {
                void *surface = D3DTexture_GetSurfaceLevel((D3DTexture *)g_armory_background.get_d3d_texture(), 0);
                if (surface)
                {
                    loaded = D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, file, size, 0, (unsigned long)-1, 0, &info) >= 0;
                    D3DResource_Release(surface);
                }
            }
        }
    }
    free(file);
    if (!loaded)
        port_write_error("armory: no background picture (data/ui/armory_background.jpg)\n");
    return loaded;
}

bool armory_background_draw(const rectangle2d *window_bounds)
{
    if (g_armory_background_state == 0)
        g_armory_background_state = armory_background_load() ? 1 : -1;
    if (g_armory_background_state != 1)
        return false;
    point2d points[4]; // top left, bottom left, bottom right, top right
    points[0].x = window_bounds->x0; points[0].y = window_bounds->y0;
    points[1].x = window_bounds->x0; points[1].y = window_bounds->y1;
    points[2].x = window_bounds->x1; points[2].y = window_bounds->y1;
    points[3].x = window_bounds->x1; points[3].y = window_bounds->y0;
    rasterizer_quad_screenspace_explicit(points, 0xffffffff, g_armory_background, false, c_rasterizer::_alpha_blend_opaque);
    return true;
}

} // namespace

// Before the pane's widgets: whether the window manager draws it as the armory (then only its model widget), and
// the backdrop over the screens under it.
extern "C" bool modern_armory_screen_render_begin(long screen_name, const rectangle2d *window_bounds)
{
    if (screen_name != _start_menu_string_start_menu_settings_appearance_model || !modern_armory_setting_enabled() || !window_bounds)
    {
        if (g_armory_object_only)
        {
            // other screens' model widgets draw the Spartan in its room again
            g_armory_object_only = false;
            g_modern_armory_texture_camera = false;
        }
        return false;
    }
    const s_armory_view &v = g_armory_views[g_armory_view_sequence & 1];
    if (!v.valid)
        return false;
    // the Spartan alone in its picture: none of the room it stands in, so it stands in the hangar
    g_armory_object_only = true;
    g_modern_armory_texture_camera = true;
    const s_armory_canvas c = armory_canvas(window_bounds);
    if (armory_background_draw(window_bounds))
        return true;
    // no picture: dark steel, lighter toward the floor, with columns to the sides
    const float w = (float)(window_bounds->x1 - window_bounds->x0) / c.scale + 2.0f;
    const float left = ((float)window_bounds->x0 - c.x) / c.scale - 1.0f;
    for (long band = 0; band < 24; band++)
    {
        const float y0 = -40.0f + band * 35.0f, y1 = y0 + 36.0f;
        armory_rect(c, left, y0, left + w, y1, 0xff000000u | armory_backdrop(y0 + 18.0f));
    }
    armory_rect(c, left, 560, left + w, 562, 0x30a9d6ea);
    const float pillars[4][2] = { { 0, 70 }, { 210, 250 }, { 1100, 1140 }, { 1274, 1344 } };
    for (long i = 0; i < 4; i++)
        armory_rect(c, pillars[i][0], 0, pillars[i][1], 560, 0x40000000);
    const float light[8] = { 560, 0, 784, 0, 900, 700, 444, 700 };
    armory_quad(c, light, 0x0ca9d6ea);
    return true;
}

// After the pane's model widget: the armory's panels.
extern "C" void modern_armory_screen_render_end(const rectangle2d *window_bounds)
{
    const s_armory_view &v = g_armory_views[g_armory_view_sequence & 1];
    if (v.valid && window_bounds)
        armory_draw(armory_canvas(window_bounds), v);
}

// The Visor Color row of Settings > Appearance > Colors (Custom Cosmetics, start_menu_settings_appearance_colors.cpp):
// drawn under Halo 3's colour rows, in their place and size, after the pane's widgets.
s_appearance_visor_row g_appearance_visor_row;

extern "C" void appearance_colors_visor_render(long screen_name, const rectangle2d *window_bounds)
{
    const s_appearance_visor_row row = g_appearance_visor_row;
    if (screen_name != _start_menu_string_start_menu_settings_appearance_colors || !window_bounds || !row.visible ||
        row.y1 <= row.y0 || row.x1 <= row.x0)
        return;
    // the screen's layout (1152 x 640 about its centre) to the window's pixels, as the menus scale it
    const float wh = (float)(window_bounds->y1 - window_bounds->y0);
    s_armory_canvas c;
    c.scale = wh / 640.0f;
    c.x = (float)(window_bounds->x0 + window_bounds->x1) * 0.5f;
    c.y = (float)(window_bounds->y0 + window_bounds->y1) * 0.5f;
    c.text_scale = c.scale;
    const float h = row.y1 - row.y0;
    if (row.focused)
    {
        // Halo 3's highlight: an orange bar fading to the right
        armory_rect(c, row.x0, row.y0, row.x0 + (row.x1 - row.x0) * 0.6f, row.y1, 0xc0a5512a);
        armory_rect(c, row.x0 + (row.x1 - row.x0) * 0.6f, row.y0, row.x1, row.y1, 0x907a3d2a);
    }
    const long visor = PIN(row.visor, 0, k_visor_color_count - 1);
    const unsigned long label = row.focused ? 0xffffffff : 0xff6f7d96;
    armory_text(c, row.x0 + 21.0f, row.y0 + 1.0f, row.x1, row.y1, _body_text_font, label, _text_justification_left,
        L"VISOR COLOR", false, 1.0f);
    // the colour: a swatch and its name, with arrows while the row has the focus
    const float sx = row.x0 + (row.x1 - row.x0) * 0.58f;
    real_rgb_color rgb;
    rgb.red = k_visor_color_rgb[visor][0];
    rgb.green = k_visor_color_rgb[visor][1];
    rgb.blue = k_visor_color_rgb[visor][2];
    armory_rect(c, sx, row.y0 + h * 0.22f, sx + h * 0.56f, row.y1 - h * 0.22f, 0xff000000u | (armory_pack(rgb) & 0xffffff));
    armory_frame(c, sx, row.y0 + h * 0.22f, sx + h * 0.56f, row.y1 - h * 0.22f, 1.0f, row.focused ? 0xffffffff : 0x80ffffff);
    wchar_t name[48];
    armory_copy(name, NUMBEROF(name), k_visor_color_names[visor], true);
    if (row.focused)
    {
        wchar_t arrows[48];
        armory_copy(arrows, NUMBEROF(arrows), L"< ", false);
        armory_append(arrows, NUMBEROF(arrows), name, false);
        armory_append(arrows, NUMBEROF(arrows), L" >", false);
        armory_copy(name, NUMBEROF(name), arrows, false);
    }
    armory_text(c, sx + h * 0.8f, row.y0 + 1.0f, row.x1 + 60.0f, row.y1, _body_text_font, label, _text_justification_left, name,
        false, 1.0f);
}
#endif
