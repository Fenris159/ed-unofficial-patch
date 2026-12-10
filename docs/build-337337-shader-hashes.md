# Game build 337337 shader hash inventory

## Status

- **State (2026-12-10): updated reference ledger for the build-337337 shader
  hash remap (#387), staged without editing `src/` or conflicting with PR
  #396.**
- **Already mapped (`243` pairs: `230` on `development` + `13` in PR #396) —
  100% (`243/243`) accounted for, with one blocking fix caught in PR #396:**
  - `233` match stock build-337337 archives via `cb1` shift (`0` ambiguity).
  - `1` (`CB53257EFE8B1696`, SRV Turret D PS) shifted in **both `cb1` and
    `cb2`**: PR #396 maps it to `141A5F60EE329B01` (the `cb1`-only
    intermediate), whereas build 337337 ships **`1DDFB30B70E72A50`**.
  - `7` are ED-UP generated (`5` `engineVelocityPatchPs` + `2` on-foot body
    hashes `8CE395239A9E204B` and `8DC55B20CD9769FA` reproduced via
    `engineVelocityPatchVsSkin` and `engineVelocityPatchPs`).
  - `2` are EDHM `t120` overrides (`19F93A94D2792964`, `4627DE2364DDE981`).
- **PR #396 unchanged-list catch:** `5` of PR #396's `7` newly cleared
  "unchanged" hashes exist verbatim in build-337337 stock, but `2`
  (`DF3503CD07F9B10C` and `F8D8A92E96419901`) are absent from build-337337
  stock archives (radar `cb2`/interface rework) and should remain unconfirmed
  unless captured live on 337337.
- **Newly resolved and staged for follow-up application (`65` of PR #396's
  `82` open hashes, plus `44DDCDEBAEA137D8` in `srv_turret_math.h`):**
  - **46 shifted pairs** in `.agents/build-337337/shader_archive_pending.txt`
    (`35` stock `cb1` + `10` stock radar `cb2` + `1` ED-UP
    `engineVelocityPatchPs`; **note `24214E7C45496BE0 -> 1EEA0A40E001BB7A`
    also shifts its `ForwardColumns` row from `8` to `7` in
    `flat_projection_recipes.h:155`**).
  - **20 confirmed-unchanged hashes** in
    `.agents/build-337337/shader_archive_unchanged.txt` (`15` stock + `5`
    EDHM overrides with `0` edits on both override and underlying stock).
- **Remaining open from PR #396's `82` (`17` total across 4 files; `15` of
  `19` non-zero files drop to `0`):**
  - **13 non-stock EDHM overrides** awaiting EDHM's build-337337 update (`1`
    `cb1`-shifted `A8A8C196617726EA -> 8D81E5613F993F0D`, `6` hooked to
    `cb2`-shifted radar PSs, `2` hooked to the rewritten radar disc PS, `4`
    historical/not in current `ShaderFixes`).
  - **4 unfound hashes:** `8C08EB252B0F6095` (rewritten radar disc PS paired
    with `DF3503CD07F9B10C`), `A8570CC2875ECC7C` (alternate target-sphere PS),
    and `1FBA99C4911D7ACF` / `DB113566B6A59C5B` (both supplied-axis particle
    billboard **VS** hashes, already absent since build `334473`).
- **Full before/after lookup:** see `docs/build-337337-hash-changes.md` for
  all `289` known `334925 -> 337337` hash shifts (`46` pending + `13` PR #396
  with the `CB53257EFE8B1696 -> 1DDFB30B70E72A50` fix + `230` on
  `development`) and all `20` newly confirmed-unchanged hashes.

---

## Method and static archive coverage

Build `2026.12.08.337337` ships **8,155** unique stock DXBC blobs across its
static shader containers:

- `Win64/EffectsBinary/Effects_Win64_SM50.arc` (897 shader records)
- `Win64/EffectsBinary/Effects2_Win64_SM50.arc` (1,824 shader records)
- `PlanetShaders/S1.arc` (51 shader records) and `PlanetShaders/*.csa` (209 raw DXBC)
- `EliteDangerous64.exe` embedded shader streams (5,314 records + 1 raw DXBC)

Four independent verification passes completed coverage across the corpus:

1. **`cb1` reverse remap & cut-row sweep:** running all 8,155 stock blobs
   through `.agents/build-337337/shader_remap.cpp --reverse` produced `0`
   checksum/token errors and `0` ambiguity flags on every matched hash,
   reproducing 233 of 243 existing `shader_map.txt` pairs with `0`
   disagreements. An exhaustive sweep across `cb0..cb4` row shifts (`K=0..336`,
   deltas `-2..+2`, 459 dynamically indexed shaders, 13.76M hash evaluations)
   confirmed the exact removed `cb1` row stays in `211..221` with no missed
   `cb1` remap.
2. **Radar `cb2` scalar/packing shift proof:** Frontier also changed the `cb2`
   packing across radar shaders in `Effects2_Win64_SM50.arc` (adding a scalar
   slot in radar PS `cb2` tails, repacking `cb2[2].xy -> cb2[1].zw` and
   `cb2[2].w -> cb2[2].x` in radar contact VS/PS pairs, and shifting
   `cb2[8..11] -> cb2[7..10]` in the radar local-key marker VS). Reversing the
   exact `cb2` layout delta resolves **11** stock radar shaders bit-for-bit
   (`10` newly pending + `1` correction to PR #396's `CB53257EFE8B1696`). All
   7 resolved radar PSs simultaneously match both their 64-bit ED-UP FNV-1a-64
   hash and their 64-bit 3Dmigoto FNV-1(0) hook hash (128-bit double proof).
3. **ED-UP patcher reproductions:** running ED-UP's own shader patchers on
   build-337337 stock bytecode reproduced all 8 generated hashes bit-for-bit:
   the 5 `engineVelocityPatchPs` hashes already in `shader_map.txt`, the
   pending `BCF75CEA37060EAE -> D04BB7D212805D01` (`598174B6C0A54038` +
   `6879A569958A0AB7`), and both previously-absent on-foot body hashes
   (`B959D660CFF69FDF` → `engineVelocityPatchVsSkin` → `8CE395239A9E204B`;
   `634A942BBE49F2BD` + `B959D660CFF69FDF` → `engineVelocityPatchPs` with
   `skinExport=true` → `8DC55B20CD9769FA`).
4. **EDHM `ShaderFixes` audit and secondary asset scan:** assembling all 77
   installed EDHM `ShaderFixes/*.txt` overrides (verified bit-for-bit against
   both calibration pairs `0D617929FED842F0 -> 4627DE2364DDE981` and
   `CAD1F585EDDC5641 -> 19F93A94D2792964`) proved **10** of the previously
   unfound hashes are exact byte-for-byte EDHM overrides and confirmed **5**
   EDHM hashes unchanged on build 337337. A full secondary scan of all 108,417
   `Win64/00..0f` asset files (including 55,145 nested streams up to 1 GiB)
   found `0` additional stock DXBC containers.

## Blocking findings affecting PR #396 (`e54f59e9`)

1. **`CB53257EFE8B1696` (SRV Turret D PS) maps to `1DDFB30B70E72A50`, not
   `141A5F60EE329B01`:** PR #396 computed `141A5F60EE329B01` by running
   forward `cb1`-only `shader_remap` on a 334925 dump and noted it was absent
   from the 2026-12-10 build-337337 dump. On build-337337 stock
   `1DDFB30B70E72A50` (`Effects2_Win64_SM50.arc`), reversing **only `cb2`**
   (`cb2[2].x -> cb2[2].w`, `cb2[13].yzw -> cb2[13].xyz`, 6 edits) reproduces
   `141A5F60EE329B01` bit-for-bit, while reversing **`cb1 + cb2`** (2 `cb1` +
   6 `cb2` = 8 edits) simultaneously reproduces `CB53257EFE8B1696` and
   3Dmigoto hook `ad901c638154978f`.
2. **Two of PR #396's seven "confirmed unchanged" hashes are absent from build
   337337:** `015EF9349EC097E8`, `37649F54AD53319C`, `AC3CE66FBAF0FA9A`,
   `B98B140FC83B4448`, and `FCF7BD2896751D96` are present verbatim in
   build-337337 stock, but **`DF3503CD07F9B10C`** (`flat_projection_recipes.h`,
   `srv_turret_math.h`, `holo_families.h`) and **`F8D8A92E96419901`**
   (`holo_families.h`, `kHoloIconCore`) are absent from all 8,155 stock
   shaders. Neither reads `cb1 >= 222`, so forward `shader_remap` on a 334925
   dump reported `0` edits; both should stay on `unconfirmed_hashes.txt` until
   captured on 337337.

## Newly resolved shifted pairs (46, pending application)

Staged in `.agents/build-337337/shader_archive_pending.txt` (`OLD NEW source`,
directly readable by `.agents/build-337337/shader_apply_map.py`). All 46
entries have `ambiguous = false`. Twenty of these 46 old hashes (`11` `cb1` +
`9` `cb2`) appear in `tools/flat_temporal_test/traces/*.bin`, so the follow-up
code PR must append all 46 pairs to `kTraceHashTo337337` and run
`flat_temporal_test --trace-remap`.

### `cb1`-shifted stock and ED-UP patcher pairs (36)

| 334925 | 337337 | Edits | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---:|---|---|
| `0544F1CC95FD1F12` | `D1D5D30894F7C143` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `1989E6D3B405FDE0` | `85CA0AD783DA26B9` | 2 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_material.h`, `native_on_foot_f115.h`, `srv_turret_hud_shader.h` (+3 src) (+15 tools) |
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
| `5DAD41AA66757CE3` | `D3C1A35B5A0136EA` | 2 | `Effects_Win64_SM50.arc` | `eye_draw_snapshot.h`, `galaxy_map_ui.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+1 src) (+6 tools) |
| `63C6E375A08C78AA` | `CCBB3121C0FB009E` | 6 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` |
| `66B08F89E4926C01` | `D815573FC36B1A8B` | 88 | `Effects_Win64_SM50.arc` | `concourse_cull_core.h` (+1 tools) |
| `66F17D60A9A835AD` | `D228425FB6DD4EF3` | 3 | `Effects2_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `6855D1919FC5E0C0` | `3E93C4A69DE22A8D` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `6B8C26FAC5558C6C` | `04E1EB5F97868490` | 165 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `7F770D61DEA7CD30` | `54C6487721F96748` | 53 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h`, `cockpit_glass_shader.h` (+1 tools) |
| `818212B5F404C002` | `56DFF5FD25277EA9` | 4 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+3 tools) |
| `925ACEDA0153AA5B` | `F021E50C34D03EA8` | 2 | `Effects_Win64_SM50.arc` | `holo_material.h`, `ui_layer_math.h` (+5 tools) |
| `9A664735737E2667` | `8C6E6AD86810F715` | 87 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `A2965EC2931A39C8` | `2A24AB58F7A95816` | 31 | `Effects_Win64_SM50.arc` | `eye_panel_snapshot.h`, `flat_projection_recipes.h`, `holo_material.h`, `srv_turret_hud_shader.h` (+2 src) (+10 tools) |
| `AFED1D4B087E18A9` | `5D76F1D90E099318` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `B7413239ADAFF32A` | `053081A03F068DD9` | 11 | `Effects2_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `B75A6FF2CA9FA5D6` | `DBF16A9F9B1E37C7` | 7 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `flat_runtime.cpp` (+1 tools) |
| `BCF75CEA37060EAE` | `D04BB7D212805D01` | 4 | ED-UP `engineVelocityPatchPs` on `598174B6C0A54038` + `6879A569958A0AB7` | `engine_velocity.cpp`, `engine_velocity_families.h` (+1 tools) |
| `BD43EB1E0AAEFC7A` | `9B6B586E561C3475` | 4 | `Effects_Win64_SM50.arc` | `flat_forward_light.h` (+1 tools) |
| `C8FBD8A982C0729C` | `26A5403C87B54344` | 7 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+2 tools) |
| `CAB49794BB439D03` | `7AB21760DAE294AB` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h`, `flat_runtime.cpp` (+1 tools) |
| `CC4E0188DB8E7300` | `443D5EDF13279AA7` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h` |
| `D0B9213C1F248335` | `5DFD210DE37D3310` | 88 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (+3 tools) |
| `EAB8A1C95A13FFBE` | `4BFF67D4B566EE0C` | 31 | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h`, `holo_material.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+1 src) (+15 tools) |
| `F7AF326DCBE36AE9` | `063437213420E7C2` | 12 | `Effects_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `F90EA0D834A8B44E` | `D05331492B9D936E` | 42 | `Effects2_Win64_SM50.arc` | `cockpit_glass_core.h`, `cockpit_glass_probe_core.h` (+1 tools) |

### `cb2`-shifted stock radar pairs (10, all in `Effects2_Win64_SM50.arc`)

Every PS row below was double-verified against both its 64-bit ED-UP FNV-1a-64
hash and its 64-bit 3Dmigoto FNV-1(0) hook hash; every VS row reproduces its
64-bit ED-UP hash bit-for-bit.

> **Projection-row alert:** `24214E7C45496BE0 -> 1EEA0A40E001BB7A` drops a
> row before the clip matrix (`cb2` decl `13 -> 12`), moving its
> `ForwardColumns` matrix from `cb2[8..11]` (`8`) to **`cb2[7..10]` (`7`)**.
> Update `flat_projection_recipes.h:155` (and its test in
> `tools/flat_temporal_test/flat_projection_recipe_tests.h:106`) alongside the
> hash swap. `A2C2D5510BF1926D -> BF08C0104A38A843` keeps `ForwardColumns, 7`
> and `9B34C331902DC1ED -> 8D82BA2B60F10B95` keeps `ForwardColumns, 8`.

| 334925 | 337337 | Stage | `cb2` edits | `cb2` layout delta & notes | Primary `src/d3d11/` & `tools/` hits |
|---|---|---|---:|---|---|
| `0C8FCDB6A3BECCE6` | `49BD3C06FF10CF20` | PS | 8 | `decl 14->13`, row `-1` + tail `+1` scalar (`3dm=a555a6cdc80553e3`) | `flat_projection_recipes.h` (+3 tools) |
| `1E1C49DC51C0E509` | `17CAE5374E4920D6` | PS | 6 | `decl 13->14`, tail `+1` scalar (`3dm=b1f29dc866cb17fa`) | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `24214E7C45496BE0` | `1EEA0A40E001BB7A` | VS | 17 | `decl 13->12`, `cb2[2].xy->cb2[1].zw`, **`ForwardColumns 8 -> 7`** | `flat_projection_recipes.h` (+3 tools) |
| `3AD8AABF289A1D8E` | `58EB965B872A735B` | PS | 6 | `cb2[2].w->cb2[2].x` + tail `+1` scalar (`3dm=97e6b9ff825cb157`) | `flat_projection_recipes.h` (+4 tools) |
| `3B3433E4FEBBC37B` | `1DDF92CA04191F82` | PS | 5 | Tail `+1` scalar (`3dm=5d106a121c0a90bc`) | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+4 tools) |
| `44DDCDEBAEA137D8` | `363A5DBB96D238A9` | VS | 4 | `cb2[2].xy->cb2[1].zw`, `cb2[2].w->cb2[2].x` (SRV Turret D VS) | `srv_turret_hud_shader.h`, `srv_turret_math.h` (+1 tools) |
| `65861AC394D51526` | `C35DCD932351F64F` | PS | 1 | Tail `+1` scalar (`3dm=2b803276d219086b`) | `flat_projection_recipes.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `9B34C331902DC1ED` | `8D82BA2B60F10B95` | VS | 3 | `cb2[3].w->cb2[3].z` (`ForwardColumns 8` unchanged) | `flat_projection_recipes.h`, `holo_families.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+6 tools) |
| `A2C2D5510BF1926D` | `BF08C0104A38A843` | VS | 4 | `cb2[2].xy->cb2[1].zw`, `cb2[2].w->cb2[2].x` (`ForwardColumns 7` unchanged) | `flat_projection_recipes.h`, `holo_families.h` (+5 tools) |
| `F321711CF47EB970` | `93834CF07473437C` | PS | 5 | Tail `+1` scalar (`3dm=d5838a28179d8e0d`) | `flat_projection_recipes.h` (+5 tools) |

## Newly confirmed-unchanged hashes (20, pending confirmation)

Staged in `.agents/build-337337/shader_archive_unchanged.txt`. Fifteen match
build-337337 stock bytecode with `0` edits and `ambiguous = false`; five match
installed EDHM `ShaderFixes/*.txt` overrides whose bytecode and underlying
stock build-337337 shaders both have `0` edits. All 20 can be removed from
`.agents/build-337337/unconfirmed_hashes.txt` without changing source literals.

| Hash (unchanged on 337337) | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---|
| `07B3F82100F29401` | `EliteDangerous64.exe` | `flat_runtime.cpp`, `flat_runtime_model.h` (+2 tools) |
| `143AAE0597E2F7BF` | `EliteDangerous64.exe` | `vr_hud_glow_math.h`, `vr_star_glow_math.h` (+9 tools) |
| `219323C8C025AD94` | `Effects_Win64_SM50.arc` | `ui_layer_math.h` (+1 tools) |
| `25D5F73A4616093B` | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `eye_draw_snapshot.h` (+4 tools) |
| `2D8263CC54D55398` | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `3D8442D2FC1DCADD` | `EliteDangerous64.exe` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `70E6FCA6CF692D2A` | `EliteDangerous64.exe` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `738A98ED038E58B7` | `Effects_Win64_SM50.arc` | `holo_material.h` (+5 tools) |
| `7F894EB5B6BA82A1` | EDHM `9129cec0b67ffecf-vs.txt` (stock `E904D334BC8B11EA`, `0` edits) | `eye_draw_snapshot.h` |
| `89B662E266E5D73E` | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+2 tools) |
| `9107E72CB016CC02` | `Effects_Win64_SM50.arc` | `scrim_fix.cpp`, `scrim_fix.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+2 src) (+3 tools) |
| `952BBB182CE12A51` | `Effects_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `99C21CEB7A699821` | `EliteDangerous64.exe` | `eye_tonemap_snapshot.h`, `tonemap_admit.h` (+6 tools) |
| `B1CA8D8EEF7C886D` | EDHM `35ba0b484a75eb96-ps.txt` (stock `8DEF46452FA459F5`, `0` edits) | `flat_projection_recipes.h` |
| `B4786E0A0B199285` | `Effects_Win64_SM50.arc` | `holo_material.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h`, `vscreen.cpp` (+1 tools) |
| `BD0FEB3276C8B2D7` | EDHM `91badcb77f115370-ps.txt` (stock `964221955A9E77E7`, `0` edits) | `ui_layer_math.h` |
| `BF2302BCC7B434DB` | `EliteDangerous64.exe` | `flat_dof_blur_math.h`, `flat_runtime.cpp`, `flat_runtime_model.h` (+3 tools) |
| `C67370DE72E4422C` | EDHM `3c368da8a7c2c1cb-ps.txt` (stock `869FFF43E875906E`, `0` edits) | `flat_projection_recipes.h` |
| `CB7AF179DF4E6A60` | EDHM `2e754bfb531333cf-ps.txt` (stock `DBF1725726018F52`, `0` edits) | `flat_projection_recipes.h` |
| `F2F872B191F656D5` | `Effects_Win64_SM50.arc` | `ui_depth.cpp`, `ui_layer_math.h` (+1 tools) |

## Cross-check of already-mapped hashes (`development` + PR #396)

All 243 pairs across `development` (230) and PR #396 (13) are now **100%
accounted for**:

- **233 / 243** are present in stock build-337337 archives and reverse-map via
  `cb1` with `0` disagreements and `0` ambiguity — including PR #396's
  `EEAAC839A9F09448 -> 8E88218C7D01FB3A` (`Effects_Win64_SM50.arc`, 13 edits)
  and `F786D34B5E118D5E -> 74FE3DE912E6354D` (`Effects_Win64_SM50.arc`, 24
  edits).
- **10 / 243** are not direct `cb1`-only stock archive blobs; every one now
  has exact provenance:

| 334925 | 337337 | Origin in `shader_map.txt` | Provenance |
|---|---|---|---|
| `042056C6AC779D4E` | `6DDBAE35CE149FB6` | `dump` | ED-UP `engineVelocityPatchPs` on stock PS `3505920C4AF897A7` + VS `01BC4D64051EFDEF` |
| `0D617929FED842F0` | `4627DE2364DDE981` | `fixture` | EDHM `t120` override (`ShaderFixes/9c8893e01f362425-ps.txt`, 2 `b1` edits) |
| `194DD6A677084A74` | `8DC55B20CD9769FA` | `dump` | ED-UP `engineVelocityPatchPs(skinExport=true)` on stock PS `634A942BBE49F2BD` + VS `B959D660CFF69FDF` (4 `b1` edits) |
| `25CC28229319DFA8` | `54A18153C0018AF1` | `dump` | ED-UP `engineVelocityPatchPs` on stock PS `2CB80C50F6800E89` |
| `2F924695596C8195` | `27FAD72AF3E0A191` | `dump` | ED-UP `engineVelocityPatchPs` on stock PS `D058BF44A4CAFD22` |
| `9D800F45B12A6AAC` | `8CE395239A9E204B` | `dump` | ED-UP `engineVelocityPatchVsSkin` (reg 5) on stock VS `B959D660CFF69FDF` (8 `b1` edits) |
| `C21E17F391CC04AF` | `321C0CDC195E77CF` | `dump` | ED-UP `engineVelocityPatchPs` on stock PS `4351BB298DD54DB0` |
| `C4835018A5128866` | `C2CF2B4AFEF9C352` | `dump` | ED-UP `engineVelocityPatchPs` on stock PS `BE4D858CA791CEC9` |
| `CAD1F585EDDC5641` | `19F93A94D2792964` | `fixture` | EDHM `t120` strip override (`ShaderFixes` match, 4 `b1` edits) |
| `CB53257EFE8B1696` | **`1DDFB30B70E72A50`** (PR #396 has `141A5F60EE329B01`) | `dump334925` | **PR #396 fix:** `Effects2_Win64_SM50.arc` `cb1+cb2` shift (2 `cb1` + 6 `cb2` edits; `141A5F60EE329B01` is only the `cb1`-only intermediate) |

## SRV turret literals (`src/d3d11/srv_turret_math.h`, 23 distinct hashes)

**21 of 23** literals are now resolved or confirmed unchanged bit-for-bit; only
the rewritten radar disc pair (`DF3503CD07F9B10C` + `8C08EB252B0F6095`) awaits
live flight confirmation:

| Literal (`development` / PR #396) | Build-337337 hash | Reverse 334925 | Edits | Status |
|---|---|---|---:|---|
| `0465548F9DE478A3` | `0465548F9DE478A3` | `2CECEC3065EF0D4A` | 2 `b1` | already remapped & verified |
| `CB53257EFE8B1696` (PR #396: `141A5F60EE329B01`) | **`1DDFB30B70E72A50`** | `CB53257EFE8B1696` | 2 `b1` + 6 `b2` | **PR #396 fix** (`cb1+cb2` shift; `141A` is `cb1`-only) |
| `1989E6D3B405FDE0` | `85CA0AD783DA26B9` | — | 2 `b1` | newly resolved (pending) |
| `1E1C49DC51C0E509` | `17CAE5374E4920D6` | — | 6 `b2` | newly resolved (pending, `cb2`) |
| `3B3433E4FEBBC37B` | `1DDF92CA04191F82` | — | 5 `b2` | newly resolved (pending, `cb2`) |
| `44DDCDEBAEA137D8` | `363A5DBB96D238A9` | — | 4 `b2` | newly resolved (pending, `cb2`) |
| `59A23EE4E4F29063` | `59A23EE4E4F29063` | `A4D03619D631B186` | 2 `b1` | already remapped & verified |
| `5DAD41AA66757CE3` | `D3C1A35B5A0136EA` | — | 2 `b1` | newly resolved (pending) |
| `65861AC394D51526` | `C35DCD932351F64F` | — | 1 `b2` | newly resolved (pending, `cb2`) |
| `8C08EB252B0F6095` | — | — | — | unfound (radar disc PS interface rewritten in 337337; structural candidates `109EC520C264F17A` / `476BFE0758D13373` family — confirm on flight) |
| `8F0406C30FE7F2DC` | `8F0406C30FE7F2DC` | `5559BD94B6852E83` | 5 `b1` | already remapped & verified |
| `9611A454527F7FEB` | `9611A454527F7FEB` | `9611A454527F7FEB` | 0 | confirmed unchanged |
| `9A80F437CC6C9D3C` | `9A80F437CC6C9D3C` | `81216C77F90DEDD6` | 2 `b1` | already remapped & verified |
| `9B34C331902DC1ED` | `8D82BA2B60F10B95` | — | 3 `b2` | newly resolved (pending, `cb2`) |
| `A2965EC2931A39C8` | `2A24AB58F7A95816` | — | 31 `b1` | newly resolved (pending) |
| `B232077D472397FD` | `B232077D472397FD` | `C4B4B334B26E81A9` | 2 `b1` | already remapped & verified |
| `B4786E0A0B199285` | `B4786E0A0B199285` | `B4786E0A0B199285` | 0 | confirmed unchanged |
| `B932058F26B76691` | `B932058F26B76691` | `B932058F26B76691` | 0 | confirmed unchanged |
| `DF3503CD07F9B10C` | — | — | — | unfound (radar disc VS interface rewritten in 337337; structural candidate `2A6B42C61152A2B2` — confirm on flight; also mistakenly cleared in PR #396) |
| `E6E29EE4A860F7BE` | `E6E29EE4A860F7BE` | `E95634B0F61D218F` | 2 `b1` | already remapped & verified |
| `EAB8A1C95A13FFBE` | `4BFF67D4B566EE0C` | — | 31 `b1` | newly resolved (pending) |
| `F8B8F9BD03EE64A5` | `F8B8F9BD03EE64A5` | `A888D51024D9798E` | 2 `b1` | already remapped & verified |
| `F98A4172A82672DD` | `F98A4172A82672DD` | `EA02FAC2BD6C643C` | 2 `b1` | already remapped & verified |

## Remaining open hashes from PR #396's 82 (17 total)

Once the 65 pending resolutions above (`45` shifted from `unconfirmed_hashes.txt`
+ `20` confirmed unchanged) are applied, **15 of the 19** non-zero files in
`.agents/build-337337/unconfirmed_hashes.txt` drop to `0`
(`concourse_cull_core.h`, `engine_velocity_families.h`,
`cockpit_glass_probe_core.h`, `flat_star_glow_math.h`, `flat_runtime.cpp`,
`holo_material.h`, `cockpit_glass_core.h`, `eye_tonemap_snapshot.h`,
`flat_dof_blur_math.h`, `ui_depth.cpp`, `ui_layer_math.h`,
`eye_draw_snapshot.h`, `eye_panel_snapshot.h`, `flat_forward_light.h`,
`vr_hud_glow_math.h`). Only **4** files retain open entries (plus
`holo_families.h` if PR #396 restores `F8D8A92E96419901`).

### Non-stock EDHM overrides awaiting EDHM's 337337 update (13 hashes, 3 files)

All 9 installed-`ShaderFixes` rows below are byte-exact matches to EDHM's
assembled `.txt` overrides; the 4 historical rows are already documented as
EDHM overrides in `src/` and `docs/` and are not present in the current 77
`ShaderFixes` files. (The 5 EDHM hashes whose override and underlying stock
shaders are both unchanged on 337337 are listed in the unchanged table above.)

| File | Line (PR #396) | Hash | EDHM `ShaderFixes` file & build-337337 status |
|---|---:|---|---|
| `src/d3d11/flat_mono_frame.h` | L168 | `EAA5F18F10533BD1` | Historical EDHM mono-frame bloom/tone PS (not in current `ShaderFixes`) |
| `src/d3d11/flat_projection_recipes.h` | L92 | `76BF170A625F18E3` | `c96ccbcb35950166-ps.txt` (radar disc PS; underlying stock interface rewritten) |
| `src/d3d11/flat_projection_recipes.h` | L93 | `02CC981DF36257C3` | `0f80d300a37639f3-ps.txt` (radar disc PS; underlying stock interface rewritten) |
| `src/d3d11/flat_projection_recipes.h` | L154 | `EC998602427115F3` | `a555a6cdc80553e3-ps.txt` (hooks `cb2`-shifted stock `0C8FCDB6A3BECCE6 -> 49BD3C06FF10CF20`) |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8A8C196617726EA` | `9798f7cba8194a6c-ps.txt` (`b1` shift predicts `8D81E5613F993F0D`, hooks `E95634B0F61D218F -> E6E29EE4A860F7BE`, new 3dm `b8091a679addbe1b-ps.txt`; confirm against EDHM's 337337 release) |
| `src/d3d11/flat_projection_recipes.h` | L394 | `16F88966C091FC55` | Historical EDHM PS (hooks `b1`-shifted stock `A2965EC2931A39C8 -> 2A24AB58F7A95816`; not in current `ShaderFixes`) |
| `src/d3d11/flat_projection_recipes.h` | L396 | `62FB9466E5F672F3` | Historical EDHM PS paired with `vs_1A6EE8FA9FE4F7B6` (not in current `ShaderFixes`) |
| `src/d3d11/flat_projection_recipes.h` | L397 | `289C3EA6EA3EFAF9` | `d5838a28179d8e0d-ps.txt` (hooks `cb2`-shifted stock `F321711CF47EB970 -> 93834CF07473437C`) |
| `src/d3d11/flat_projection_recipes.h` | L398 | `0FAE3495E01DE787` | `2b803276d219086b-ps.txt` (hooks `cb2`-shifted stock `65861AC394D51526 -> C35DCD932351F64F`) |
| `src/d3d11/flat_projection_recipes.h` | L400 | `5270C41523EAF95A` | `b1f29dc866cb17fa-ps.txt` (hooks `cb2`-shifted stock `1E1C49DC51C0E509 -> 17CAE5374E4920D6`) |
| `src/d3d11/flat_projection_recipes.h` | L401 | `4F39912FEED610E2` | `97e6b9ff825cb157-ps.txt` (hooks `cb2`-shifted stock `3AD8AABF289A1D8E -> 58EB965B872A735B`) |
| `src/d3d11/flat_projection_recipes.h` | L402 | `9FDA9FAB05B654BD` | `5d106a121c0a90bc-ps.txt` (hooks `cb2`-shifted stock `3B3433E4FEBBC37B -> 1DDF92CA04191F82`) |
| `src/d3d11/flat_ui_layer_math.h` | L123 | `0D4329BDF65DE8F7` | Historical EDHM `kFlatUiSourceTonePsEdhm` (not in current `ShaderFixes`) |

### Unfound hashes (4 from PR #396's 82, plus 2 falsely cleared in PR #396)

| File | Line (PR #396) | Hash | Classification and next step |
|---|---:|---|---|
| `src/d3d11/flat_projection_recipes.h` | L92 | `8C08EB252B0F6095` | Radar disc PS paired with `DF3503CD07F9B10C`. Frontier added `__USER_RADAR_LOCALKEY_COLOUR` to the radar disc VS/PS interface in build 337337 (structural successor family: `cb1[91]/cb2[22]` PSs such as `109EC520C264F17A` / `476BFE0758D13373`). Capture live in a 337337 cockpit/SRV flight to confirm exact runtime hash(es); do not promote without capture. |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8570CC2875ECC7C` | Alternate target-sphere PS paired with `vs_8F0406C30FE7F2DC` alongside EDHM `A8A8C196617726EA` (which hooks `E95634B0F61D218F -> E6E29EE4A860F7BE`). Absent from all 8,155 stock shaders and from the current 77 `ShaderFixes`; likely an alternate/historical EDHM override of stock `EA02FAC2BD6C643C -> F98A4172A82672DD`. |
| `src/d3d11/particle_fix.cpp` | L237 | `1FBA99C4911D7ACF` | Supplied-axis particle billboard **VS** (`particle_fix.cpp:215`). Already absent from Frontier's static effects archive since build `334473` (`docs/build-334473.md:18`); retired historical hash. |
| `src/d3d11/particle_fix.cpp` | L237 | `DB113566B6A59C5B` | Supplied-axis particle billboard **VS** (`particle_fix.cpp:215`). Already absent from Frontier's static effects archive since build `334473` (`docs/build-334473.md:18`); retired historical hash. |
| `src/d3d11/flat_projection_recipes.h` / `srv_turret_math.h` / `holo_families.h` | L91 | `DF3503CD07F9B10C` | *(Falsely cleared as unchanged in PR #396.)* Radar disc VS (`ForwardColumns, 6`). Absent from all 8,155 build-337337 stock shaders; structural build-337337 successor is `2A6B42C61152A2B2` (`cb2[10]`, `ForwardColumns, 6`, adds `__USER_RADAR_LOCALKEY_COLOUR` output). Confirm on a 337337 flight before adopting. |
| `src/d3d11/holo_families.h` | L35 | `F8D8A92E96419901` | *(Falsely cleared as unchanged in PR #396.)* Radar star icon core VS (`kHoloIconCore`, paired with `ps_16196F69ADE35E77`, both absent from build-337337 stock). Confirm on a 337337 flight. |

## Applying the pending hashes in a follow-up code PR

After PR #396 lands (with `CB53257EFE8B1696 -> 1DDFB30B70E72A50` corrected and
`DF3503CD07F9B10C` / `F8D8A92E96419901` kept open):

1. Apply `.agents/build-337337/shader_archive_pending.txt` across `src/` and
   `tools/` (note `.agents/build-337337/shader_apply_map.py` holds
   `srv_turret*` and `native_on_foot*` by default, so update
   `srv_turret_math.h`, `srv_turret_hud_shader.h`, `native_on_foot_f115.h`,
   and `tools/srv_turret_hud_test/` explicitly for the turret/HUD hashes).
2. Update `flat_projection_recipes.h:155` and
   `tools/flat_temporal_test/flat_projection_recipe_tests.h:106` so
   `1EEA0A40E001BB7A` (remapped from `24214E7C45496BE0`) patches
   `ForwardColumns, 7` (`cb2[7..10]`) instead of `8`.
3. Append all 46 pairs to `.agents/build-337337/shader_map.txt` and to
   `kTraceHashTo337337` in `tools/flat_temporal_test/flat_temporal_test.cpp`,
   then run `flat_temporal_test --trace-remap tools\flat_temporal_test\traces`.
4. Remove all 65 resolved/confirmed-unchanged hashes (`45` shifted from
   `unconfirmed_hashes.txt` + `20` unchanged) from
   `.agents/build-337337/unconfirmed_hashes.txt`, update the summary counts in
   `docs/build-337337.md`, and remove the staged `shader_archive_pending.txt`
   and `shader_archive_unchanged.txt` files once folded into `shader_map.txt`.
5. Validate the code PR through the full native Windows build and capture a
   cockpit/SRV flight on 337337 to confirm the radar disc/icon successors
   (`2A6B42C61152A2B2` + `109EC520`/`476BFE07` family, `kHoloIconCore`) and
   verify `1EEA0A40E001BB7A` jittering at `cb2[7..10]`.
