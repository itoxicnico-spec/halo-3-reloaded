#ifndef INTERFACE_ARMOR_UNLOCK_SETTING_H
#define INTERFACE_ARMOR_UNLOCK_SETTING_H

// PC: the Unlock All Armor setting ([display] unlock_all_armor, HALO3_UNLOCK_ALL_ARMOR; live: Start Menu > Settings >
// Gameplay / HUD). Off by default: armor is earned as in Halo 3. On, c_player_profile_interface's
// get_hidden_unlockable_unlocked answers yes for every armor piece; no achievement, skull or campaign progress is given.

#if !defined(_XBOX) || defined(__clang__)
extern "C" int __cdecl port_config_unlock_all_armor(void); // 1 on, 0 off

static __forceinline bool armor_unlock_setting_enabled()
{
    return port_config_unlock_all_armor() != 0;
}
#else
static __forceinline bool armor_unlock_setting_enabled() { return false; }
#endif

#endif // INTERFACE_ARMOR_UNLOCK_SETTING_H
