# Skull visor helmet (fork feature)

Goal: one custom skull helmet that belongs in Halo 3, cleanroom only.
No ripped assets from other Halo games, no retail/MCC files committed,
every player supplies their own disc data as usual.

## Design

A bone-white skull carved/etched into the EVA helmet's big visor,
battle-scuffed, original artwork drawn from primitive shapes for this
fork (`skull_visor_art.h`, 256x256 alpha mask: 255 = bone, 0 = visor).
Emile-inspired in concept only; nothing traced or copied.

## What is implemented

- Opt-in setting, retail default off, following CONTRIBUTING.md:
  `[display] skull_visor` / `HALO3_SKULL_VISOR`, live, default `0`,
  getter `port_config_skull_visor()` in `port_config.{h,c}`.
- The original skull mask artwork, ready to composite.
- Unlock-all armor (separate branch/PR) makes EVA available to equip.

## Why there is no new armor permutation entry

Armor permutations are not defined in source. They come from the
retail `mulg` (multiplayer globals) tag inside the player's own map
data: `model_customization_get_overrides_for_placement`
(`tu/objectslibxbox/model_customization.cpp`) reads region/permutation
overrides from that tag, and the appearance only carries indices
(`model_permutations[2][4]`, 5 bits each on the wire). Adding a real
new permutation means synthesizing tag data at load time and keeping
it consistent for networking/theater — a much larger, riskier change,
and other players without the fork would not see it.

The clean first version is therefore a local visual override: when
`skull_visor` is on and the local player wears EVA, composite the
skull mask over the visor material at texture/material load time.
Local-only, opt-in, retail untouched when off.

## Blocker: renderer hook needs disc data to identify the visor

There is no existing texture-replacement hook. `port/data/texture_convert.*`
converts Xenos bitmaps without tag names, so the EVA visor bitmap
cannot be identified from source alone; it must be identified against
real retail data (bitmap tag name/index and its UV layout on the EVA
helmet), which only exists on the player's disc and must never be
uploaded or committed.

Next step with a local build + disc: log bitmap tag names as textures
load, find the EVA visor bitmap, then composite
`k_skull_visor_mask` over it (bone-white, slight alpha so the visor
sheen shows through) gated on `port_config_skull_visor()`, and tune
placement/scale to the visor UVs. Then verify in the appearance
preview and in-game, screenshots per CONTRIBUTING.md.

## Test steps (once the hook lands)

1. Build with your own disc data (official container build).
2. Set `skull_visor = 1` in halo3.ini (or `HALO3_SKULL_VISOR=1`).
3. Equip the EVA helmet (unlocked by the unlock-all change).
4. Check the appearance preview, then in-game third person/theater:
   skull centered on the visor, scuffs visible, no stretching.
5. Set it back to `0`: retail visor returns, nothing else changes.
