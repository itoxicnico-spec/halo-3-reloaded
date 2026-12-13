# Skull visor helmet (fork feature)

Goal: one custom skull helmet that belongs in Halo 3, cleanroom only.
No ripped assets from other Halo games, no retail/MCC files committed,
every player supplies their own disc data as usual.

## Design

A glowing icy blue/cyan skull visible inside the EVA helmet's big
visor: deep blue/violet glass, dark hollow eye sockets and nose
cavity, defined cheekbones, teeth along the bottom, frosty ethereal
glow. Original artwork created for this fork in that style
(`skull_visor_art.h`, 256x256 palette-indexed RGBA texture, 128-color
palette, alpha 240 so a hint of visor sheen can show through).
No reference image or game asset was copied or traced.

## What is implemented

- Opt-in setting, retail default off, following CONTRIBUTING.md:
  `[display] skull_visor` / `HALO3_SKULL_VISOR`, live, default `0`,
  getter `port_config_skull_visor()` in `port_config.{h,c}`.
- The original glowing-skull visor artwork, ready to composite.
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
`k_skull_visor_pixels`/`k_skull_visor_palette` over it (alpha 240 so
a hint of visor sheen shows through) gated on
`port_config_skull_visor()`, and tune
placement/scale to the visor UVs. Then verify in the appearance
preview and in-game, screenshots per CONTRIBUTING.md.

## Test steps (once the hook lands)

1. Build with your own disc data (official container build).
2. Set `skull_visor = 1` in halo3.ini (or `HALO3_SKULL_VISOR=1`).
3. Equip the EVA helmet (unlocked by the unlock-all change).
4. Check the appearance preview, then in-game third person/theater:
   glowing blue skull centered on the visor, sockets/teeth readable,
   no stretching.
5. Set it back to `0`: retail visor returns, nothing else changes.
