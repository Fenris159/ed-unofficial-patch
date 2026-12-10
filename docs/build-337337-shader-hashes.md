# Game build 337337 shader hash inventory

## Status

- **State (2026-12-09): reference ledger for the build-337337 shader hash
  remap (#387), staged without editing `src/` or conflicting with PR #396.**
- **Already mapped (`243` pairs: `230` on `development` + `13` in PR #396):**
  `233` match stock build-337337 shader archives with `0` disagreements and
  `0` ambiguity; `5` are ED-UP `engineVelocityPatchPs` marker substitutions
  reproduced bit-for-bit from build-337337 stock shaders; `2` are EDHM `t120`
  replacements (`19F93A94D2792964`, `4627DE2364DDE981`); `3` are absent from
  static archives (`8DC55B20CD9769FA`, `8CE395239A9E204B`, `141A5F60EE329B01`).
- **Newly resolved and staged for follow-up application (`51` of the `82`
  hashes left open by PR #396, all `0` ambiguity):**
  - **36 shifted pairs** in `.agents/build-337337/shader_archive_pending.txt`
    (`35` from stock build-337337 shader archives + `1` ED-UP
    `engineVelocityPatchPs` substitution `BCF75CEA37060EAE -> D04BB7D212805D01`).
  - **15 confirmed-unchanged stock hashes** in
    `.agents/build-337337/shader_archive_unchanged.txt` (`0` edits).
- **Remaining open after applying the 51 resolutions (`31` total across 6
  files; 13 of 19 non-zero files drop to 0):**
  - **8 established non-stock EDHM overrides** (`4` files; documented in
    `src/` and `docs/`).
  - **23 unfound hashes** (`3` files: `20` in `flat_projection_recipes.h`,
    `2` in `particle_fix.cpp`, `1` in `ui_layer_math.h`). Absent from all
    scanned static game archives and asset containers; absence does not prove
    non-stock origin.
- **Next:** land PR #396, apply `.agents/build-337337/shader_archive_pending.txt`
  and prune `.agents/build-337337/unconfirmed_hashes.txt` in a follow-up code
  PR (including `kTraceHashTo337337` and `--trace-remap` on all 17 flat
  traces), and capture EDHM-free build-337337 bytecode for the 23 unfound
  hashes.
- **Full before/after lookup:** see `docs/build-337337-hash-changes.md` for all
  `279` known `334925 -> 337337` hash shifts (`36` pending + `13` PR #396 +
  `230` on `development`) alongside the `15` newly confirmed-unchanged hashes.

---

## Method and static archive coverage

Build `2026.12.08.337337` ships **8,155** unique stock DXBC blobs across its
static shader containers:

- `Win64/EffectsBinary/Effects_Win64_SM50.arc` (897 shader records)
- `Win64/EffectsBinary/Effects2_Win64_SM50.arc` (1,824 shader records)
- `PlanetShaders/S1.arc` (51 shader records) and `PlanetShaders/*.csa` (209 raw DXBC)
- `EliteDangerous64.exe` embedded raw-deflate (`talfed`) shader streams (5,314 records + 1 raw DXBC)

Running all 8,155 stock blobs through PR #396's `.agents/build-337337/shader_remap.cpp`
in `--reverse` mode produced **0** checksum/token errors and **0** ambiguity
flags on every matched hash, reproducing 233 of 243 existing `shader_map.txt`
pairs with **0** disagreements. One additional non-stock pair
(`BCF75CEA37060EAE -> D04BB7D212805D01`) was computed directly by running
ED-UP's `engineVelocityPatchPs` on build-337337 stock PS `598174B6C0A54038`
with VS `6879A569958A0AB7` (cross-checked bit-for-bit against reversed 334925
`51EE1F922FD220B0` -> `BCF75CEA37060EAE`, and verified via `shader_remap --reverse`).

A full scan of the remaining static `Win64/00..0f` asset containers (zlib,
FREA/FRES, RIFF, and bounded nested-zlib streams) found no additional valid
DXBC blobs. Static absence does not prove non-stock origin for the remaining
23 unfound hashes; runtime shader captures without EDHM are still needed to
classify them.

## Newly resolved shifted pairs (36, pending application)

Staged in `.agents/build-337337/shader_archive_pending.txt` (`OLD NEW source`,
directly readable by `.agents/build-337337/shader_apply_map.py`). All 36
entries have `ambiguous = false`. Eleven of these 36 old hashes also appear
across all 17 binary files in `tools/flat_temporal_test/traces/*.bin`, so the
follow-up code PR must also append all 36 pairs to `kTraceHashTo337337` and
run `flat_temporal_test --trace-remap`.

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
| `66B08F89E4926C01` | `D815573FC36B1A8B` | 88 | `Effects2_Win64_SM50.arc` | `concourse_cull_core.h` (+1 tools) |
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

## Newly confirmed-unchanged stock hashes (15, pending confirmation)

Staged in `.agents/build-337337/shader_archive_unchanged.txt`. All 15 match
build-337337 stock bytecode with `0` edits and `ambiguous = false` and can be
removed from `.agents/build-337337/unconfirmed_hashes.txt` without changing
source literals.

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
| `89B662E266E5D73E` | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+2 tools) |
| `9107E72CB016CC02` | `Effects_Win64_SM50.arc` | `scrim_fix.cpp`, `scrim_fix.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h` (+2 src) (+3 tools) |
| `952BBB182CE12A51` | `Effects_Win64_SM50.arc` | `flat_star_glow_math.h` |
| `99C21CEB7A699821` | `EliteDangerous64.exe` | `eye_tonemap_snapshot.h`, `tonemap_admit.h` (+6 tools) |
| `B4786E0A0B199285` | `Effects_Win64_SM50.arc` | `holo_material.h`, `srv_turret_hud_shader.h`, `srv_turret_math.h`, `vscreen.cpp` (+1 tools) |
| `BF2302BCC7B434DB` | `EliteDangerous64.exe` | `flat_dof_blur_math.h`, `flat_runtime.cpp`, `flat_runtime_model.h` (+3 tools) |
| `F2F872B191F656D5` | `Effects_Win64_SM50.arc` | `ui_depth.cpp`, `ui_layer_math.h` (+1 tools) |

## Cross-check of already-mapped hashes (`development` + PR #396)

All 243 pairs across `development` (230) and PR #396 (13) were cross-checked
against the build-337337 stock corpus:

- **233 / 243** are present in stock build-337337 archives and reverse-map
  with **0 disagreements** and **0 ambiguity** — including PR #396's
  `EEAAC839A9F09448 -> 8E88218C7D01FB3A` (`Effects_Win64_SM50.arc`, 13 edits)
  and `F786D34B5E118D5E -> 74FE3DE912E6354D` (`Effects_Win64_SM50.arc`, 24
  edits), which were computed forward from a 334925 dump.
- **10 / 243** are absent from the static stock corpus:

| 334925 | 337337 | Origin in `shader_map.txt` | Provenance |
|---|---|---|---|
| `042056C6AC779D4E` | `6DDBAE35CE149FB6` | `dump` | ED-UP `engineVelocityPatchPs` reproduction from stock PS `3505920C4AF897A7` + VS `01BC4D64051EFDEF` |
| `0D617929FED842F0` | `4627DE2364DDE981` | `fixture` | EDHM `t120` colour/config override (matches installed `ShaderFixes/9c8893e01f362425-ps.txt` after `b1` shift) |
| `194DD6A677084A74` | `8DC55B20CD9769FA` | `dump` | Absent from static archives (captured in runtime dump; not classified non-stock) |
| `25CC28229319DFA8` | `54A18153C0018AF1` | `dump` | ED-UP `engineVelocityPatchPs` reproduction from stock PS `2CB80C50F6800E89` |
| `2F924695596C8195` | `27FAD72AF3E0A191` | `dump` | ED-UP `engineVelocityPatchPs` reproduction from stock PS `D058BF44A4CAFD22` |
| `9D800F45B12A6AAC` | `8CE395239A9E204B` | `dump` | Absent from static archives (captured in runtime dump; not classified non-stock) |
| `C21E17F391CC04AF` | `321C0CDC195E77CF` | `dump` | ED-UP `engineVelocityPatchPs` reproduction from stock PS `4351BB298DD54DB0` |
| `C4835018A5128866` | `C2CF2B4AFEF9C352` | `dump` | ED-UP `engineVelocityPatchPs` reproduction from stock PS `BE4D858CA791CEC9` |
| `CAD1F585EDDC5641` | `19F93A94D2792964` | `fixture` | EDHM `t120` strip replacement for stock `CF534B32` (`tools/engine_velocity_test/engine_velocity_test.cpp`) |
| `CB53257EFE8B1696` | `141A5F60EE329B01` | `dump334925` | Absent from static archives (PR #396 forward remap from 334925 dump; not classified non-stock) |

## SRV turret literals (`src/d3d11/srv_turret_math.h`, 23 distinct hashes)

Checked against `src/d3d11/srv_turret_math.h` as of PR #396 (`CB53257EFE8B1696`
remapped to `141A5F60EE329B01`): 8 already remapped and verified,
3 confirmed unchanged, 4 newly resolved (pending in
`shader_archive_pending.txt`), and 8 unfound statically:

| Literal (PR #396) | Build-337337 hash | Reverse 334925 | Edits | Status |
|---|---|---|---:|---|
| `0465548F9DE478A3` | `0465548F9DE478A3` | `2CECEC3065EF0D4A` | 2 | already remapped & verified |
| `141A5F60EE329B01` | — | — | — | unfound statically (PR #396 forward remap of `CB53257EFE8B1696`) |
| `1989E6D3B405FDE0` | `85CA0AD783DA26B9` | — | 2 | newly resolved (pending) |
| `1E1C49DC51C0E509` | — | — | — | unfound |
| `3B3433E4FEBBC37B` | — | — | — | unfound |
| `44DDCDEBAEA137D8` | — | — | — | unfound |
| `59A23EE4E4F29063` | `59A23EE4E4F29063` | `A4D03619D631B186` | 2 | already remapped & verified |
| `5DAD41AA66757CE3` | `D3C1A35B5A0136EA` | — | 2 | newly resolved (pending) |
| `65861AC394D51526` | — | — | — | unfound |
| `8C08EB252B0F6095` | — | — | — | unfound |
| `8F0406C30FE7F2DC` | `8F0406C30FE7F2DC` | `5559BD94B6852E83` | 5 | already remapped & verified |
| `9611A454527F7FEB` | `9611A454527F7FEB` | `9611A454527F7FEB` | 0 | confirmed unchanged |
| `9A80F437CC6C9D3C` | `9A80F437CC6C9D3C` | `81216C77F90DEDD6` | 2 | already remapped & verified |
| `9B34C331902DC1ED` | — | — | — | unfound |
| `A2965EC2931A39C8` | `2A24AB58F7A95816` | — | 31 | newly resolved (pending) |
| `B232077D472397FD` | `B232077D472397FD` | `C4B4B334B26E81A9` | 2 | already remapped & verified |
| `B4786E0A0B199285` | `B4786E0A0B199285` | `B4786E0A0B199285` | 0 | confirmed unchanged |
| `B932058F26B76691` | `B932058F26B76691` | `B932058F26B76691` | 0 | confirmed unchanged |
| `DF3503CD07F9B10C` | — | — | — | unfound |
| `E6E29EE4A860F7BE` | `E6E29EE4A860F7BE` | `E95634B0F61D218F` | 2 | already remapped & verified |
| `EAB8A1C95A13FFBE` | `4BFF67D4B566EE0C` | — | 31 | newly resolved (pending) |
| `F8B8F9BD03EE64A5` | `F8B8F9BD03EE64A5` | `A888D51024D9798E` | 2 | already remapped & verified |
| `F98A4172A82672DD` | `F98A4172A82672DD` | `EA02FAC2BD6C643C` | 2 | already remapped & verified |

## Remaining open hashes (31 total)

Once the 51 pending resolutions above are applied, **13 of the 19** non-zero
files in `.agents/build-337337/unconfirmed_hashes.txt` drop to `0`
(`concourse_cull_core.h`, `engine_velocity_families.h`,
`cockpit_glass_probe_core.h`, `flat_star_glow_math.h`, `flat_runtime.cpp`,
`holo_material.h`, `cockpit_glass_core.h`, `eye_tonemap_snapshot.h`,
`flat_dof_blur_math.h`, `ui_depth.cpp`, `eye_panel_snapshot.h`,
`flat_forward_light.h`, `vr_hud_glow_math.h`). Only 6 files retain open
entries.

### Established non-stock EDHM overrides (8 hashes, 4 files)

These hashes are already documented in `src/` and `docs/` as 3Dmigoto/EDHM
shader overrides and are absent from Frontier's stock archives:

| File | Line (PR #396) | Hash | Context |
|---|---:|---|---|
| `src/d3d11/eye_draw_snapshot.h` | L129 | `7F894EB5B6BA82A1` | EDHM VS override alongside `vs_E904D334BC8B11EA` |
| `src/d3d11/flat_mono_frame.h` | L168 | `EAA5F18F10533BD1` | EDHM mono-frame bloom/tone PS reference |
| `src/d3d11/flat_projection_recipes.h` | L154 | `EC998602427115F3` | EDHM PS override paired with `vs_24214E7C45496BE0` |
| `src/d3d11/flat_projection_recipes.h` | L311 | `CB7AF179DF4E6A60` | EDHM PS override paired with `vs_72A645B0F8726E57` |
| `src/d3d11/flat_projection_recipes.h` | L394 | `16F88966C091FC55` | EDHM PS override paired with `vs_9A80F437CC6C9D3C` (hooks shifted stock `A2965EC2931A39C8 -> 2A24AB58F7A95816`) |
| `src/d3d11/flat_projection_recipes.h` | L395 | `B1CA8D8EEF7C886D` | EDHM PS override paired with `vs_B7790CBFC6554097` |
| `src/d3d11/flat_projection_recipes.h` | L396 | `62FB9466E5F672F3` | EDHM PS override paired with `vs_1A6EE8FA9FE4F7B6` |
| `src/d3d11/flat_ui_layer_math.h` | L123 | `0D4329BDF65DE8F7` | `kFlatUiSourceTonePsEdhm` (EDHM UI source tone PS) |

### Unfound hashes (23 hashes, 3 files)

Absent from all scanned build-337337 shader archives and static asset
containers. Absence does not prove non-stock origin; classifying them requires
captured bytecode from an EDHM-free build-337337 flight covering SRV
turret/HUD, map sprites, and explosion particles:

| File | Line (PR #396) | Hash | Context |
|---|---:|---|---|
| `src/d3d11/flat_projection_recipes.h` | L41 | `F321711CF47EB970` | PS paired with `vs_5453D19B6D362364` |
| `src/d3d11/flat_projection_recipes.h` | L42 | `A2C2D5510BF1926D` | VS paired with `ps_3AD8AABF289A1D8E` / `ps_4F39912FEED610E2` |
| `src/d3d11/flat_projection_recipes.h` | L43 | `3AD8AABF289A1D8E` | PS paired with `vs_A2C2D5510BF1926D` |
| `src/d3d11/flat_projection_recipes.h` | L44 | `9B34C331902DC1ED` | VS paired with `ps_3B3433E4FEBBC37B` / `ps_9FDA9FAB05B654BD` |
| `src/d3d11/flat_projection_recipes.h` | L45 | `3B3433E4FEBBC37B` | PS paired with `vs_9B34C331902DC1ED` |
| `src/d3d11/flat_projection_recipes.h` | L92 | `76BF170A625F18E3` | PS paired with `vs_DF3503CD07F9B10C` |
| `src/d3d11/flat_projection_recipes.h` | L92 | `8C08EB252B0F6095` | PS paired with `vs_DF3503CD07F9B10C` |
| `src/d3d11/flat_projection_recipes.h` | L93 | `02CC981DF36257C3` | PS paired with `vs_DF3503CD07F9B10C` |
| `src/d3d11/flat_projection_recipes.h` | L94 | `65861AC394D51526` | PS paired with `vs_B932058F26B76691` |
| `src/d3d11/flat_projection_recipes.h` | L95 | `1E1C49DC51C0E509` | PS paired with `vs_9611A454527F7FEB` |
| `src/d3d11/flat_projection_recipes.h` | L153 | `24214E7C45496BE0` | VS paired with `ps_0C8FCDB6A3BECCE6` and EDHM `ps_EC998602427115F3` |
| `src/d3d11/flat_projection_recipes.h` | L154 | `0C8FCDB6A3BECCE6` | PS paired with `vs_24214E7C45496BE0` |
| `src/d3d11/flat_projection_recipes.h` | L314 | `C67370DE72E4422C` | PS paired with `vs_A47A3315FFF5E2E4` |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8570CC2875ECC7C` | PS paired with `vs_8F0406C30FE7F2DC` |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8A8C196617726EA` | PS paired with `vs_8F0406C30FE7F2DC` |
| `src/d3d11/flat_projection_recipes.h` | L397 | `289C3EA6EA3EFAF9` | PS paired with `vs_5453D19B6D362364` |
| `src/d3d11/flat_projection_recipes.h` | L398 | `0FAE3495E01DE787` | PS paired with `vs_B932058F26B76691` |
| `src/d3d11/flat_projection_recipes.h` | L400 | `5270C41523EAF95A` | PS paired with `vs_9611A454527F7FEB` |
| `src/d3d11/flat_projection_recipes.h` | L401 | `4F39912FEED610E2` | PS paired with `vs_A2C2D5510BF1926D` |
| `src/d3d11/flat_projection_recipes.h` | L402 | `9FDA9FAB05B654BD` | PS paired with `vs_9B34C331902DC1ED` |
| `src/d3d11/particle_fix.cpp` | L237 | `1FBA99C4911D7ACF` | Explosion / particle PS list |
| `src/d3d11/particle_fix.cpp` | L237 | `DB113566B6A59C5B` | Explosion / particle PS list |
| `src/d3d11/ui_layer_math.h` | L1116 | `BD0FEB3276C8B2D7` | `kUiPsMapSpriteA` (paired with `kUiVsMapSprite = 9B1195D037242B7A`) |

## Applying the pending hashes in a follow-up code PR

After PR #396 merges into `development`:

1. Apply `.agents/build-337337/shader_archive_pending.txt` across `src/` and
   `tools/` (note that `.agents/build-337337/shader_apply_map.py` holds
   `srv_turret*` and `native_on_foot*` by default, so update
   `srv_turret_math.h`, `srv_turret_hud_shader.h`, `native_on_foot_f115.h`,
   and `tools/srv_turret_hud_test/` explicitly for the 4 shared turret/HUD
   hashes).
2. Append the 36 pairs to `.agents/build-337337/shader_map.txt` and to
   `kTraceHashTo337337` in `tools/flat_temporal_test/flat_temporal_test.cpp`,
   then run `flat_temporal_test --trace-remap tools\flat_temporal_test\traces`.
3. Remove all 51 resolved hashes (36 shifted + 15 unchanged) from
   `.agents/build-337337/unconfirmed_hashes.txt`, update the summary counts in
   `docs/build-337337.md`, and remove the staged `shader_archive_pending.txt`
   and `shader_archive_unchanged.txt` files once folded into `shader_map.txt`.
4. Validate the code PR through the full native Windows build.
