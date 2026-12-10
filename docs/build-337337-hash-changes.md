# Game build 334925 -> 337337 shader hash changes (before / after)

## Status

- **State (2026-12-10): side-by-side before/after hash lookup for all `290`
  known `src/` build `334925 -> 337337` shader hash shifts, `7` trace-only
  `cb1` PS shifts, and `22` newly confirmed-unchanged hashes (#387).**
- **Scope:** intentionally tracks the build-337337 retarget delta (shifted
  pairs and newly resolved entries from `unconfirmed_hashes.txt`), not the
  `149` hashes already confirmed unchanged on `development` / PR #396 or all
  `8,155` stock shaders.
- **Breakdown of the `290` `src/` shifted pairs (`+ 7` trace-only):**
  - **46 newly resolved pure CB/patch pairs (pending application):** staged in
    `.agents/build-337337/shader_archive_pending.txt` (`35` stock `cb1` + `10`
    stock radar `cb2` + `1` ED-UP `engineVelocityPatchPs`, all `0` ambiguity;
    `24214E7C45496BE0 -> 1EEA0A40E001BB7A` also moves `ForwardColumns` row
    `8 -> 7`).
  - **1 proven stock interface rewrite (`DF3503CD07F9B10C -> 2A6B42C61152A2B2`):**
    reproduced bit-for-bit via two independent reconstructions; held out of
    blind text-swap so `srv_turret_hud_shader.h` signature C and the live
    build-337337 radar disc PS companion update together.
  - **13 in PR #396 (`1fc26d2f`, all CI checks green):** pending CODEOWNER
    merge into `development` (`12` verified via `cb1` + `CB53257EFE8B1696 ->
    1DDFB30B70E72A50` verified via `cb1 + cb2`). PR #357 (`0e263f04`, stacked
    on `1fc26d2f`, all CI checks green) also adopts `6B8C26FAC5558C6C ->
    04E1EB5F97868490` in `engine_velocity_families.h` /
    `flat_projection_recipes.h:172`.
  - **230 already applied on `development`:** in
    `.agents/build-337337/shader_map.txt` (`221` verified in stock archives,
    `7` ED-UP patcher reproductions including `8CE395239A9E204B` and
    `8DC55B20CD9769FA`, `2` EDHM `t120` overrides — `100%` proven).
  - **7 trace-only `cb1` PS pairs (not in `src/`):** proven from stock
    archives and corroborated by an external live 337337 capture; cover `174`
    unsupported saved events in `tools/flat_temporal_test/traces/*.bin` and
    are kept outside `.agents/build-337337/shader_archive_pending.txt`.
- **Confirmed unchanged (`before == after`):** `22` newly verified hashes
  staged in `.agents/build-337337/shader_archive_unchanged.txt` (`15` stock +
  `7` EDHM overrides with `0` edits on both override and underlying stock).
- **Also resolved as non-stock ED-UP outputs (`2`):** `1FBA99C4911D7ACF` and
  `DB113566B6A59C5B` in `particle_fix.cpp` are ED-UP's own compiled August-2026
  HLSL replacements (not stock shaders).
- **Companion ledger:** see `docs/build-337337-shader-hashes.md` for all
  verification passes, `22/23` resolved/unchanged `srv_turret_math.h` literals,
  the `12` EDHM overrides awaiting EDHM's 337337 update (including predicted
  `cb1` remaps for `A8570CC2`, `A8A8C196`, `16F88966`), and the only `2`
  remaining unresolved stock hashes (`8C08EB252B0F6095`, `F8D8A92E96419901`).

---

## Pending changes (46 newly resolved, not yet applied to `src/`)

Each row shows the current `334925` hash in `development` alongside its
verified `337337` replacement (`0` ambiguity across all 46: `35` stock `cb1` +
`1` ED-UP `engineVelocityPatchPs` + `10` stock radar `cb2` shifts):

### `cb1`-shifted stock and ED-UP patcher pairs (36)

| Before (334925) | After (337337) | `b1` edits | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---:|---|---|
| `0544F1CC95FD1F12` | `D1D5D30894F7C143` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `1989E6D3B405FDE0` | `85CA0AD783DA26B9` | 2 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_material.h`, `native_on_foot_f115.h` (+4 src) (+15 tools) |
| `1B285CBC9F185D4D` | `156D7F419561D79C` | 19 | `Effects_Win64_SM50.arc` | `particle_fix.cpp`, `particle_fix.h` |
| `1DEF9D1F9183B1B8` | `66E61A3AF1EC2717` | 2 | `Effects_Win64_SM50.arc` | `ui_layer_math.h` |
| `29D8624FD690277F` | `BCDC9661DBA23078` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `2A4B54153FBF97EE` | `2C7B8241A33972D4` | 42 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` (+1 tools) |
| `3245BAA85513D01B` | `471CBAD0CA230874` | 6 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` |
| `34A1475B2C790DFA` | `FBC4C231191EBE17` | 80 | `Effects_Win64_SM50.arc` | `concourse_cull_core.h` (+1 tools) |
| `3B4EDBBAF1BA87BF` | `07F627073915726F` | 42 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` (+1 tools) |
| `3EAF4DB5B3E21089` | `24F234D71C21AEAF` | 41 | `Effects2_Win64_SM50.arc` | `cockpit_glass_probe_core.h` (+2 tools) |
| `42747CC92CF844C4` | `8BF3105E514BC612` | 53 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h`, `cockpit_glass_shader.h` (+1 tools) |
| `4BF640EED290C885` | `909BA27B6AED88F2` | 42 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` (+1 tools) |
| `51EE1F922FD220B0` | `598174B6C0A54038` | 4 | `Effects2_Win64_SM50.arc` | `engine_velocity.cpp`, `engine_velocity_families.h`, `flat_projection_recipes.h` (+2 tools) |
| `5DAD41AA66757CE3` | `D3C1A35B5A0136EA` | 2 | `Effects_Win64_SM50.arc` | `eye_draw_snapshot.h`, `galaxy_map_ui.h`, `srv_turret_hud_shader.h` (+2 src) (+6 tools) |
| `63C6E375A08C78AA` | `CCBB3121C0FB009E` | 6 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` |
| `66B08F89E4926C01` | `D815573FC36B1A8B` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h` (+1 tools) |
| `66F17D60A9A835AD` | `D228425FB6DD4EF3` | 3 | `Effects2_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `6855D1919FC5E0C0` | `3E93C4A69DE22A8D` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `6B8C26FAC5558C6C` | `04E1EB5F97868490` | 165 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (PR #357 `0e263f04` adds `04E1` beside `6B8C`; collapse on apply) (+1 tools) |
| `7F770D61DEA7CD30` | `54C6487721F96748` | 53 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h`, `cockpit_glass_shader.h` (+1 tools) |
| `818212B5F404C002` | `56DFF5FD25277EA9` | 4 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+3 tools) |
| `925ACEDA0153AA5B` | `F021E50C34D03EA8` | 2 | `Effects_Win64_SM50.arc` | `holo_material.h`, `ui_layer_math.h` (+5 tools) |
| `9A664735737E2667` | `8C6E6AD86810F715` | 87 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `A2965EC2931A39C8` | `2A24AB58F7A95816` | 31 | `Effects_Win64_SM50.arc` | `eye_panel_snapshot.h`, `flat_projection_recipes.h`, `holo_material.h` (+3 src) (+10 tools) |
| `AFED1D4B087E18A9` | `5D76F1D90E099318` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `B7413239ADAFF32A` | `053081A03F068DD9` | 11 | `Effects2_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `B75A6FF2CA9FA5D6` | `DBF16A9F9B1E37C7` | 7 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `flat_runtime.cpp` (+1 tools) |
| `BCF75CEA37060EAE` | `D04BB7D212805D01` | 4 | ED-UP `engineVelocityPatchPs` | `engine_velocity.cpp`, `engine_velocity_families.h` (+1 tools) |
| `BD43EB1E0AAEFC7A` | `9B6B586E561C3475` | 4 | `Effects_Win64_SM50.arc` | `flat_forward_light.h` (+1 tools) |
| `C8FBD8A982C0729C` | `26A5403C87B54344` | 7 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+2 tools) |
| `CAB49794BB439D03` | `7AB21760DAE294AB` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `flat_runtime.cpp` (+1 tools) |
| `CC4E0188DB8E7300` | `443D5EDF13279AA7` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h` |
| `D0B9213C1F248335` | `5DFD210DE37D3310` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+3 tools) |
| `EAB8A1C95A13FFBE` | `4BFF67D4B566EE0C` | 31 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_material.h`, `srv_turret_hud_shader.h` (+2 src) (+15 tools) |
| `F7AF326DCBE36AE9` | `063437213420E7C2` | 12 | `Effects_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `F90EA0D834A8B44E` | `D05331492B9D936E` | 42 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` (+1 tools) |

### `cb2`-shifted stock radar pairs (10, all in `Effects2_Win64_SM50.arc`)

| Before (334925) | After (337337) | `b2` edits | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---:|---|---|
| `0C8FCDB6A3BECCE6` | `49BD3C06FF10CF20` | 8 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+3 tools) |
| `1E1C49DC51C0E509` | `17CAE5374E4920D6` | 6 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `24214E7C45496BE0` | `1EEA0A40E001BB7A` | 17 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (**also `ForwardColumns 8 -> 7`**) (+3 tools) |
| `3AD8AABF289A1D8E` | `58EB965B872A735B` | 6 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+4 tools) |
| `3B3433E4FEBBC37B` | `1DDF92CA04191F82` | 5 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+4 tools) |
| `44DDCDEBAEA137D8` | `363A5DBB96D238A9` | 4 | `Effects2_Win64_SM50.arc` | `srv_turret_hud_shader.h`, `srv_turret_math.h` (+1 tools) |
| `65861AC394D51526` | `C35DCD932351F64F` | 1 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `9B34C331902DC1ED` | `8D82BA2B60F10B95` | 3 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_families.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `A2C2D5510BF1926D` | `BF08C0104A38A843` | 4 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_families.h` (+5 tools) |
| `F321711CF47EB970` | `93834CF07473437C` | 5 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+5 tools) |

### Proven stock interface rewrite (1, apply with live PS companion)

| Before (334925) | After (337337) | Change | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---|---|---|
| `DF3503CD07F9B10C` | `2A6B42C61152A2B2` | Interface rewrite (`+RADAR_LOCALKEY_COLOUR`, `v1.x->v1.w`; `ForwardColumns 6` unchanged) | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_families.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+10 tools) |

## PR #396 changes (13 pairs, head `1fc26d2f`)

| Before (334925) | After (337337) | `b1` edits | Origin | 337337 archive check |
|---|---|---:|---|---|
| `057F8E2778A5AAED` | `BDA252C98F57C13C` | 205 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `16940F576006BE65` | `CE275087FB9FAA53` | 4 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `1AE6AB9A94C0456E` | `4757660E153ACDE9` | 92 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `2C3CB8F06C1CA6BC` | `5F46DE35B4E97DD1` | 205 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `3B0B38CD96F53BC1` | `A51D9F0C69EEEBCF` | 80 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `43E5E6EB67AC751B` | `E36CA776858F585D` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `71DD9863DCFC0986` | `753E92EE407A5E9A` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `7AA0441EE0E88667` | `98B178C1002F5CBC` | 165 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `98337732C955AD01` | `95FB5584E10F396B` | 87 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `988711D4745DC5C7` | `36534E1FE44A2373` | 92 | `dump334925` | Verified (`Effects2_Win64_SM50.arc`) |
| `CB53257EFE8B1696` | `1DDFB30B70E72A50` | 2 `b1` + 6 `b2` | `arc337337` | Verified (`Effects2_Win64_SM50.arc`, fixed in `1fc26d2f`) |
| `EEAAC839A9F09448` | `8E88218C7D01FB3A` | 13 | `dump334925` | Verified (`Effects_Win64_SM50.arc`) |
| `F786D34B5E118D5E` | `74FE3DE912E6354D` | 24 | `dump334925` | Verified (`Effects_Win64_SM50.arc`) |

## Trace-only changes (7 pairs, `tools/flat_temporal_test/traces/*.bin` only)

These seven stock PS hashes appear in `tools/flat_temporal_test/traces/*.bin`
(`174` saved events total, all with the `Supported` flag clear) and have zero
references in `src/`. They are kept outside `.agents/build-337337/shader_archive_pending.txt`
so `src/` replacement stays scoped to the 46 pending production pairs:

| Before (334925) | After (337337) | `b1` edits | Source | Saved trace events (`tools/flat_temporal_test/traces/`) |
|---|---|---:|---|---|
| `4535ED6B17D6E4E7` | `EEE377DE046FCC5F` | 2 | `Effects_Win64_SM50.arc` | `2` unsupported events (`1` file) |
| `6C416587F7C22B97` | `555B4FBC12BDF3CB` | 2 | `Effects2_Win64_SM50.arc` | `62` unsupported events (`11` files) |
| `A122B5117FEDDEBE` | `E10AC234042E303A` | 4 | `Effects2_Win64_SM50.arc` | `53` unsupported events (`1` file) |
| `BBCE5387EBD6D8B1` | `B7134EBEFCBDC1DD` | 4 | `Effects2_Win64_SM50.arc` | `28` unsupported events (`4` files) |
| `CCE27E3C3850984F` | `99292F464D9D12AE` | 4 | `Effects2_Win64_SM50.arc` | `16` unsupported events (`4` files) |
| `E1C6F68FB5CA11A9` | `F11C368ECCDBB9D8` | 4 | `Effects2_Win64_SM50.arc` | `8` unsupported events (`4` files) |
| `F694F4DF8F988FAF` | `4C33A49811CA08C6` | 4 | `Effects2_Win64_SM50.arc` | `5` unsupported events (`1` file) |

## Confirmed unchanged (22 newly verified, before == after)

Fifteen stock hashes read no `cb1` row from `222` up (`0` edits, `0`
ambiguity) and seven EDHM `ShaderFixes/*.txt` overrides (plus their underlying
stock shaders) also have `0` edits on build `337337`:

| Before (334925) | After (337337) | Edits | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---:|---|---|
| `07B3F82100F29401` | `07B3F82100F29401` | 0 | `EliteDangerous64.exe` | `flat_runtime.cpp`, `flat_runtime_model.h` (+2 tools) |
| `143AAE0597E2F7BF` | `143AAE0597E2F7BF` | 0 | `EliteDangerous64.exe` | `vr_hud_glow_math.h`, `vr_star_glow_math.h` (+9 tools) |
| `219323C8C025AD94` | `219323C8C025AD94` | 0 | `Effects_Win64_SM50.arc` | `ui_layer_math.h` (+1 tools) |
| `25D5F73A4616093B` | `25D5F73A4616093B` | 0 | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `eye_draw_snapshot.h` (+4 tools) |
| `2D8263CC54D55398` | `2D8263CC54D55398` | 0 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `3D8442D2FC1DCADD` | `3D8442D2FC1DCADD` | 0 | `EliteDangerous64.exe` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `62FB9466E5F672F3` | `62FB9466E5F672F3` | 0 | EDHM v22.02 `1a696e8bae6eec02-ps.txt` | `flat_projection_recipes.h` |
| `70E6FCA6CF692D2A` | `70E6FCA6CF692D2A` | 0 | `EliteDangerous64.exe` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `738A98ED038E58B7` | `738A98ED038E58B7` | 0 | `Effects_Win64_SM50.arc` | `holo_material.h` (+5 tools) |
| `7F894EB5B6BA82A1` | `7F894EB5B6BA82A1` | 0 | EDHM `9129cec0b67ffecf-vs.txt` | `eye_draw_snapshot.h` |
| `89B662E266E5D73E` | `89B662E266E5D73E` | 0 | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+2 tools) |
| `9107E72CB016CC02` | `9107E72CB016CC02` | 0 | `Effects_Win64_SM50.arc` | `scrim_fix.cpp`, `scrim_fix.h`, `srv_turret_hud_shader.h` (+3 src) (+3 tools) |
| `952BBB182CE12A51` | `952BBB182CE12A51` | 0 | `Effects_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `99C21CEB7A699821` | `99C21CEB7A699821` | 0 | `EliteDangerous64.exe` | `eye_tonemap_snapshot.h`, `tonemap_admit.h` (+6 tools) |
| `B1CA8D8EEF7C886D` | `B1CA8D8EEF7C886D` | 0 | EDHM `35ba0b484a75eb96-ps.txt` | `flat_projection_recipes.h` |
| `B4786E0A0B199285` | `B4786E0A0B199285` | 0 | `Effects_Win64_SM50.arc` | `holo_material.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+1 src) (+1 tools) |
| `BD0FEB3276C8B2D7` | `BD0FEB3276C8B2D7` | 0 | EDHM `91badcb77f115370-ps.txt` | `ui_layer_math.h` |
| `BF2302BCC7B434DB` | `BF2302BCC7B434DB` | 0 | `EliteDangerous64.exe` | `flat_dof_blur_math.h`, `flat_runtime.cpp`, `flat_runtime_model.h` (+3 tools) |
| `C67370DE72E4422C` | `C67370DE72E4422C` | 0 | EDHM `3c368da8a7c2c1cb-ps.txt` | `flat_projection_recipes.h` |
| `CB7AF179DF4E6A60` | `CB7AF179DF4E6A60` | 0 | EDHM `2e754bfb531333cf-ps.txt` | `flat_projection_recipes.h` |
| `EAA5F18F10533BD1` | `EAA5F18F10533BD1` | 0 | EDHM v22.02 `380822531cf1f3d4-ps.txt` | `flat_mono_frame.h` |
| `F2F872B191F656D5` | `F2F872B191F656D5` | 0 | `Effects_Win64_SM50.arc` | `ui_depth.cpp`, `ui_layer_math.h` (+1 tools) |

## Already applied on `development` (230 pairs)

Complete before/after table of every pair already recorded in
`.agents/build-337337/shader_map.txt` on `development`, cross-checked against
build `337337` stock archives (`221` verified with `0` disagreements and `0`
ambiguity):

| Before (334925) | After (337337) | `b1` edits | Origin | 337337 archive check |
|---|---|---:|---|---|
| `0146ABCC53240479` | `72B92CF7CB0182D0` | 2 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `01A029C7DBD48554` | `F082A7D06B1F67DE` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `01DA82F8D0EA0C99` | `BE0937494FCBFB31` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `025B4B9FF54622ED` | `D82FF0374080640D` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `03B17F89B31C4788` | `4C0B48DA485FD229` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `042056C6AC779D4E` | `6DDBAE35CE149FB6` | — | `dump` | ED-UP `engineVelocityPatchPs` (reproduced) |
| `067CBE05E7EF7F32` | `B71DF948F4B82D89` | 42 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `06AA136E4D58CBA2` | `3E405053C3FF29DD` | 8 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `0A298DE7DF833A46` | `27C00040F754630B` | 8 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `0B5981F2AEF7D80A` | `3D65AFC3F6AB048A` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `0B71713BCDE4B6C0` | `98C38D157B844847` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `0C4E76889907B963` | `1A31088E387124E7` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `0D617929FED842F0` | `4627DE2364DDE981` | — | `fixture` | EDHM `t120` override |
| `0DF03E64DF9DBEF1` | `634A942BBE49F2BD` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `114AF608F86D9ED8` | `9431170286419DBA` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `12382D2EA45E9632` | `F576B509683F05FC` | 8 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `124D7F3F649138D4` | `CCA13AFCA326AE80` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `13B224F056C39D85` | `EB18B00A332BD15A` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `154FB5A453F3D2E9` | `069ABE1B01341B75` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `174E8D76363BE337` | `E4CC5ED18EE4BDCF` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `188A933094FB422A` | `5E17E115A911BF3A` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `194DD6A677084A74` | `8DC55B20CD9769FA` | 4 | `dump` | ED-UP `engineVelocityPatchPs(skinExport=true)` on stock `634A942B` + `B959D660` |
| `19F70CE80DA3242B` | `E6DB93C0029BF73B` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `1C5062229AA40CE4` | `39E6FABB3E793583` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `1E1E004BD5442A7A` | `17CF91951A23D316` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `203DF51758AADC4D` | `B83C108DD3EECC4B` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `235567BE2840B3ED` | `61A9C0A713B726A2` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2376A8D9AA874372` | `B96F0248A2C17B85` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2519C9050946D545` | `AB7D6E15743E6F8C` | 3 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `25CC28229319DFA8` | `54A18153C0018AF1` | — | `dump` | ED-UP `engineVelocityPatchPs` (reproduced) |
| `2684F02B9B0BB0DE` | `A0857BBD1D4191AA` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `26EA0826BD6824E6` | `E41F460D0349AF68` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `26FC402B1274EE7B` | `1B7E16923ECBAB2F` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2B3F53DDA00256E2` | `319EF4363FD82C16` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2BAE3742FEB916D9` | `785E3419173BCDBD` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `2BB766C168B450A2` | `B4B0617F15AC05C7` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2BF557356A28AA0D` | `443BD941BA403D81` | 20 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `2C3ADCD2FCD47298` | `6F6C07795D7C8ACC` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `2CECEC3065EF0D4A` | `0465548F9DE478A3` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `2F924695596C8195` | `27FAD72AF3E0A191` | — | `dump` | ED-UP `engineVelocityPatchPs` (reproduced) |
| `3028E7C6E0E097F9` | `AB0532E54BDDCBED` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `3064D7F445192FDD` | `9088752DCAD14D45` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `318693134643131A` | `432C0E037063CB72` | 7 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `33A5025C48FC8259` | `DB14AF2F2F33D220` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `33DFFE4870508698` | `EA5221804457099F` | 62 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `3434972DB5336AA4` | `4237767EC21C819F` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `34CCFAAB1EAD90BE` | `B5B01D7783BD5783` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `3507358D373C79C3` | `D520BCB07C31F89E` | 90 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `3530A6FD15EDE145` | `8EEE713148717129` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `359BF8FF5CFAA4C3` | `D18F501A6F2A6CF1` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `361CD4B7FF213A01` | `7A0059C9974D8403` | 5 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `3789CA2062E196FB` | `A80A924286B9BEB2` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `38470D38E07CBDEB` | `683FD259D160428A` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `39CC20727A27FD17` | `546890AFBE934D6F` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `3D05E7CF11AC9BEE` | `7C7D221D48456CFE` | 7 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `41152F82C6E8BE1F` | `A06033D8A3015744` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `41DDAD26FE2034A7` | `FFBB944B34245482` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `42AC0CACC9CDF72B` | `D3DFF7ED9AD76FB3` | 14 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `436193B352A2897E` | `6879A569958A0AB7` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `4411D5EF62CDC66A` | `85924DC8A6074C7C` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `4435F2E50020E7F3` | `07A6C49334B64D81` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `44C290CC444D1EBE` | `789A1FF276CBA64E` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `4504BC268E109C31` | `3EC912B4E2509CC2` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `451A82D4DD1BA254` | `46B412B3CF0A542B` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `46546443FD3C3F88` | `C0A4BB02264120C5` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `4888F2B05460FA9B` | `B72DAB5653AB1636` | 2 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `48D45E37C62839E9` | `CD4D7209BD2776ED` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `4A0748B67A27F71E` | `36BA73EB9B415820` | 6 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `4AEC439CEC7FFDCE` | `41237E1DB6480A4A` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `4BDE4DBF88C2BA27` | `801966BC89187690` | 19 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `4D24A7A6C2D12733` | `CF53603A63ECE672` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `4DBE9258D3C4D3DA` | `9FA2623BAFB4585F` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `4E4FF61E8A08FC7E` | `17D38FAC3280DC85` | 52 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `4EF6DDB075A927FA` | `E262B84818F23EF6` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `50A516DA6DFE2A7C` | `944BDEB58BDCDF10` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `5559BD94B6852E83` | `8F0406C30FE7F2DC` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `5B0068AF5630F96B` | `11828D7A3FFACCD2` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `5B4D8E894EEDA8B4` | `28D1B2FD91879AA8` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `5C1D8EF529324A22` | `ADDFAD4A6ABE2A97` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `5C36AF051B98B9F1` | `354FFA688F456FB6` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `5DA53D8B0133341E` | `78851FEC3D9213ED` | 6 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `5E417E9DF2E7F9E6` | `3424B5F5874AD629` | 8 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `5EAFFCD01B97D0C4` | `4A82105E63EEBC33` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `6041FD2D3D0164E1` | `06DFDD62A0DF8791` | 20 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `60D69AB6C65C549A` | `416EFA7992C6D7CA` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `617C6E44A034E0C2` | `F5096E66B0E96BB4` | 14 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `61AE8EB05FDC18DD` | `FABC4C3582ECC7D8` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `627FEC646836683F` | `5A87AD6A0E752E0A` | 205 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `637C27B86091BD60` | `212BB86FC85AB518` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `63B1524A9F805A4C` | `AC7319C2ADC03F66` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `669CC896CA4AA988` | `CCD6DDBE2023964D` | 22 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `66DE2CADB1F4AE6B` | `A89938EF767C26BE` | 6 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `68ABCB9FEF6CA66C` | `4699FD1D4843BE5C` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `68DDDEF04D9894AF` | `31CB1843F539317A` | 9 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `6D2158CFE759A3BE` | `6E0FF482B7C2FCE6` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `6D8886012A4C6785` | `B0F72470A44A40D8` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `6DB587D29F43A9A6` | `FCA0A99B141D833A` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `6FD4C38BA927C8C7` | `73DCE520EC5A6DDF` | 9 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `702C3974A260DE14` | `1B17001A2C27BEBF` | 87 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `70F56E2EB7032E1A` | `F36532A719856B86` | 41 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `7268762D11A610F2` | `A63F538442BEB4F0` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `72BDD292154158AD` | `E409CC47AB266661` | 5 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `75D12D8561BA8525` | `955020BEA565271E` | 92 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `76849D64AC657DB9` | `88D0953403630544` | 8 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `76ED1E4F8C72C26E` | `545C1F5A01ECFA42` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `78F5F08D02EE38CC` | `AD5A48A68F9E6C6E` | 23 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `7B0DC42D383F694C` | `B959D660CFF69FDF` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `7F9B650EC1A1E570` | `2C1D8DF41A7FDC64` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `8056C9D5F22007F9` | `8498969BB8AE955B` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `8106B439CD518CFC` | `F9434D535D23F270` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `81216C77F90DEDD6` | `9A80F437CC6C9D3C` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `8134D09E3462E904` | `13803C81BC6CFF56` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `820E5C131B99361D` | `BA25E5C3C5001497` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `84F6596FAF22CCFA` | `89DD0A0BC175604A` | 5 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `8591A46B10497299` | `2330ACA259E63141` | 80 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `864F1F949851B8DE` | `4C6ECE5D2FCDA820` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `8717694A527EC745` | `4E79695C65405FF5` | 87 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `87EF79B19297B8C4` | `447F4426B84FDA59` | 30 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `87FCE198053AA4B9` | `08833A899C67111C` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `889A5279E68F0672` | `E2DA11C67C3A1DE1` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `88DCF1164C640EC3` | `69791899DF4B9F7E` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `899165B9EE284E74` | `F7B16C89F0D913D5` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `8B589D25B2A0ADDC` | `67AE6A496923EFE7` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `8C091FFD08644E02` | `9B5E70DC18A70C28` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `91F8937EDA723663` | `5DB94CE9F5F9596F` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `939D01F28D1FEEA8` | `128798F964672DC3` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `94676B1FD0DF150F` | `EBA3FAA76D616AB6` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `94D5C556DFD6D705` | `65A104DD004F56B8` | 7 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `94EA991C3A03DBD9` | `1C3DBDA36EC6E5C0` | 3 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `95D01BA609BF7500` | `8B44D9063A1E8A39` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `98397963AAEC45D3` | `B38FE3C0DB06E947` | 6 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `989E043933A369AB` | `73947D5C6720B7D4` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `99B41C87E45319E6` | `53B07FFDC5F0794D` | 23 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `9ABF60B4B51F2C1F` | `43A738A9467F9CB6` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `9AEC596A2B036EA6` | `479789D0AA4876DF` | 20 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `9BFC7FD232328391` | `72A645B0F8726E57` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `9D800F45B12A6AAC` | `8CE395239A9E204B` | 8 | `dump` | ED-UP `engineVelocityPatchVsSkin` (reg 5) on stock `B959D660` |
| `9F4BBCFCD3B68BC9` | `5FE3BC280DFEFE15` | 21 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `A17504A2627767F2` | `249A9F129BD0A4E9` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A1CE8A95F0D23260` | `6B38CC31B29EB074` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A473A867BDDBC342` | `7D42770E56151593` | 3 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `A4A19FAF8D08E1D6` | `F7D1124819FB0569` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A4D03619D631B186` | `59A23EE4E4F29063` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `A5E2331517988BD8` | `2ACC4632020CDEC1` | 205 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A6070F9DD1CFB601` | `57FE400BE913432B` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A6A39338C06E03A1` | `2046C2F60892FFB1` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A888D51024D9798E` | `F8B8F9BD03EE64A5` | 2 | `issue387` | Verified (`Effects_Win64_SM50.arc`) |
| `A8E4D93B8B294505` | `4F35E78BB85BEEF8` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A90825082F36756E` | `CCEFE0DF627878D7` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `A9975F91040B0BCD` | `EC3AF8F78AC926EF` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `AACFDCF2FB9AD809` | `B2652AC486875E77` | 6 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `ABF539A8C5CCC1B7` | `97FDA0D073F21306` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `ACE405F428C17EF6` | `C57D51F9B5CAC21F` | 5 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `AD050E528C0E8B17` | `EC45FFADDCCA40E1` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `AE3D10F3D40D688C` | `6D0AA6D0845EFA92` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `AFBCD3ADB9092F78` | `655BAD446020636C` | 20 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `AFFEF0187F1EBC9F` | `7835A7781B08D616` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `B018D143700AB803` | `96E5335E27592314` | 2 | `issue387` | Verified (`Effects_Win64_SM50.arc`) |
| `B10B032BDFD46700` | `40A7736ED56EF38F` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `B12F7A618E1BDE98` | `2943865EDBA6E60D` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `B43A856E285815E3` | `212A6C03B44A14F0` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `B46E52A1E0B2F39C` | `867C016BF07CFF5F` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `B70DF49F678E806F` | `AADD5C4EE282FF70` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `B7650788F5DB6714` | `468BCDFA2B539B40` | 87 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `B7D50283329322C3` | `D6EF0CB9E2044EFF` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `BA16062A2EB66F1F` | `D25C297596B6A0D6` | 2 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `BB31244E30265F2D` | `CB13746679DE7928` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `BBAD1CA808E1E292` | `8176C9726939E516` | 20 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `BBDE4E71FB78528A` | `A67821C901672FE2` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `BBE58E40FE88EC80` | `4B621C3D293A069C` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `BD59C4EF0DA3B1E2` | `85238AB973FAF4F2` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `BF0CE0DA543D491F` | `518F0A13A60E2818` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `BFE51414CC3024B4` | `1393C4A69E90B3F7` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `C171BD0C4B585221` | `64082DBBD59D476E` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `C21E17F391CC04AF` | `321C0CDC195E77CF` | — | `dump` | ED-UP `engineVelocityPatchPs` (reproduced) |
| `C2208C162D010083` | `8C40A543ABE88D40` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `C31238331D8AC3D4` | `9B1195D037242B7A` | 8 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `C4835018A5128866` | `C2CF2B4AFEF9C352` | — | `dump` | ED-UP `engineVelocityPatchPs` (reproduced) |
| `C4B4B334B26E81A9` | `B232077D472397FD` | 2 | `issue387` | Verified (`Effects_Win64_SM50.arc`) |
| `C53F124D7D591509` | `56D0BD460CE63F9E` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `C6CD9AEBDEA803EE` | `D8C206D4FCE5546D` | 6 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `C7FA0C0F5DD49180` | `922068CF3AB866A7` | 13 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `CAD1F585EDDC5641` | `19F93A94D2792964` | — | `fixture` | EDHM `t120` override |
| `CB429E043DBB2506` | `8777A914179151A3` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `CB9F297EFF264251` | `BDF925F20369FAA1` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `CBB1A87D6023B2A8` | `48F3AD6ADC3C0BCD` | 88 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `CCDB2A91490F8755` | `8F2036A036B24867` | 3 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `CE844D87026C684C` | `D18C4A0170526CED` | 4 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `CF4ECC0397199145` | `C502C634EE9AFDFD` | 7 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `CF534B32F491561A` | `BE4D858CA791CEC9` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `CFC9094F7EEE21E2` | `B27B964808BA7FED` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `CFCA8FFC6B058630` | `29A981F1A8AC3462` | 2 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `D005EBB14A22EA0E` | `680412EBDED19709` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `D1281DF454A153AD` | `1F148B1E2B0E3584` | 12 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `D31DCAFA7C05CB47` | `D058BF44A4CAFD22` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `D56F859BE4781431` | `CFABD28247E7DA9E` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `D8FCE3CEA16B9B51` | `3217EC31A43D73AC` | 7 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `D95905C18B7FAD93` | `0A190932D6A6975B` | 12 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `D99AFDC250D19A3F` | `3A1F9455F5460BC6` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `DB3E8D20CF53FBC0` | `2CB80C50F6800E89` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `DB79AE788E049DFD` | `0082491602416C98` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `DC603C35BBE74B31` | `03D864AE0E759465` | 4 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `DE545DC8EE4FBB87` | `01BC4D64051EFDEF` | 6 | `issue387` | Verified (`Effects2_Win64_SM50.arc`) |
| `E23C45251B7ECDFE` | `35CF635E6F1042DD` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `E308565BF97FDE0B` | `35891B1994DFCB4A` | 8 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `E46E3E4832B2FDB0` | `3505920C4AF897A7` | 4 | `issue387` | Verified (`Effects2_Win64_SM50.arc`) |
| `E508648660A352B2` | `1A6EE8FA9FE4F7B6` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `E54F2A902E5631F6` | `40E82D7E4A32D1FF` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `E86271E464CCDC1D` | `BDEC75BB5FD84820` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `E92C14AA3E51C743` | `83B49D330B073D9A` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `E95634B0F61D218F` | `E6E29EE4A860F7BE` | 2 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `EA02FAC2BD6C643C` | `F98A4172A82672DD` | 2 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `EB5234DB6ADB491D` | `2778CA603B194DB9` | 6 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `EB686C4180DFC6A6` | `F824C9CD27C313C0` | 5 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `EB787F983BC1F5A3` | `4F5EDD992B016C8D` | 24 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `EBA95E15B0A66102` | `47AB9706D0F817FA` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `EC8132B90115EB9F` | `716F2BF29B7231D3` | 6 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `ED91F94EC94FA5C2` | `159BB11A8C0FBC9B` | 92 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `EFDF9BCB97E166A1` | `ADF1E5599CBFA24E` | 2 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `EFE42AC6142C1815` | `89C7E90B3DD97430` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `F0BAE053476F8730` | `34E6C6448C83257C` | 3 | `fixture` | Verified (`Effects_Win64_SM50.arc`) |
| `F10792B40AE3ED42` | `5302E343D5A66EAD` | 7 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `F1502353BE051A2D` | `3166A05E0D13698C` | 8 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `F1670378EE92F1E1` | `812B39C4590E5C01` | 8 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `F512712C40D93C12` | `546345D9FD8EFEC5` | 7 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `F516BF0201303B87` | `A084ED9D2DBAC4CE` | 7 | `fixture` | Verified (`Effects2_Win64_SM50.arc`) |
| `F70549D991FF0E9B` | `97078BEF0BABB4E8` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `F7A6E916F14A3B1A` | `A939F527831BDC9B` | 9 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
| `FC43E42710010343` | `4351BB298DD54DB0` | 4 | `dump` | Verified (`Effects2_Win64_SM50.arc`) |
| `FD77C2EBFFAC7D9C` | `8DE1C67BA66D0A1F` | 5 | `dump` | Verified (`Effects_Win64_SM50.arc`) |
