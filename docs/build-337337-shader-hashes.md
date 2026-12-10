# Game build 337337 shader hash inventory

## Status

- **State (2026-12-10): complete static & historical-source audit for the
  build-337337 shader hash remap (#387), with ProbabilityEngineer's reported
  live F6 role identifications below.** PR #396 (`1fc26d2f`) merged into
  `development` at `06bc1cc0`; source application remains a separate code PR.
- **Already mapped (`243` pairs on `development`, including `13` from PR #396)
  — 100% (`243/243`) proven:**
  - `233` match stock build-337337 archives via `cb1` shift (`0` ambiguity).
  - `1` (`CB53257EFE8B1696 -> 1DDFB30B70E72A50`, fixed in PR #396 `1fc26d2f`)
    matches `Effects2_Win64_SM50.arc` via `cb1 + cb2` shift (`2` `cb1` + `6`
    `cb2` edits).
  - `7` are ED-UP generated (`5` `engineVelocityPatchPs` + `2` on-foot body
    hashes `8CE395239A9E204B` and `8DC55B20CD9769FA` reproduced via
    `engineVelocityPatchVsSkin` and `engineVelocityPatchPs`).
  - `2` are EDHM `t120` overrides (`19F93A94D2792964`, `4627DE2364DDE981`).
- **Resolved/classified from PR #396 (`1fc26d2f`)'s `84` open hashes: `72`**
  (`70` static/historical + `2` live-role-resolved; `44DDCDEBAEA137D8` in
  `srv_turret_math.h` is additional to that original `84`):
  - **46 pure CB/patch shifted pairs** in
    `.agents/build-337337/shader_archive_pending.txt` (`35` stock `cb1` +
    `10` stock radar `cb2` + `1` ED-UP `engineVelocityPatchPs`; **note
    `24214E7C45496BE0 -> 1EEA0A40E001BB7A` also shifts `ForwardColumns` row
    `8 -> 7`**; see follow-up steps for PR #357 overlap).
  - **1 proven stock interface rewrite** (held out of blind text-swap because
    its VS/PS contract changed): `DF3503CD07F9B10C -> 2A6B42C61152A2B2`
    (`ForwardColumns, 6` unchanged; adds `__USER_RADAR_LOCALKEY_COLOUR` output
    and moves distance `v1.x -> v1.w`).
  - **22 confirmed-unchanged hashes** in
    `.agents/build-337337/shader_archive_unchanged.txt` (`15` stock + `7`
    EDHM overrides with `0` edits on both override and underlying stock).
  - **2 dead August-2026 ED-UP self-hashes:** `1FBA99C4911D7ACF` and
    `DB113566B6A59C5B` (`particle_fix.cpp` drops to `0`; provenance below).
- **Remaining open from PR #396's `84`: `12` non-stock EDHM overrides across
  `2` files; `18/20` non-zero files drop to `0`.** Awaiting EDHM's build-337337
  release (`3` `cb1`-shifted, `6` hooked to `cb2`-shifted radar PSs, `2` hooked
  to the rewritten radar disc PS, `1` external EDHM tone hash).
- **Reported live roles (not byte-exact historical remaps):**
  `8C08EB252B0F6095` covers SRV disc PS `109EC520C264F17A` and ship star-stalk
  PS `476BFE0758D13373`, both with VS `2A6B42C61152A2B2`; `F8D8A92E96419901`
  (`kHoloIconCore`) is VS `855D6B4132A573C7`, with companion PS
  `A7D3B388586A8A90`. See the attributed F6 report below; raw captures were not
  independently replayed. Flat projection needs both disc/stalk PSs; turret
  signature C needs only the SRV pair and a simultaneous interface update.
- **Complete hash lookup:** `docs/build-337337-hash-changes.md` catalogs all
  `489` ED-UP-referenced hashes (`290` `shader_map`/pending shifts + `7`
  trace-only + `150` pre-existing & `22` newly confirmed unchanged `src/` + `3`
  tools-only unchanged + `15` non-stock + `2` live-role-resolved);
  `docs/build-337337-stock-shaders.md` catalogs all `8,155` stock build-337337
  DXBC shaders across the game.
- **External live corroboration & trace-only addendum:** `164/164` externally
  reported live 337337 PS hashes and sizes match the stock corpus (`36` active
  `src/` + `912477AEF6958379` comment/tools already unchanged, `0` `src/` gaps)
  and add `7` trace-only `cb1` PS pairs (`174` unsupported trace events).

---

## Method and static archive coverage

Build `2026.12.08.337337` ships **8,155** unique stock DXBC blobs across its
static shader containers (`856` VS, `6,606` PS, `693` CS):

- `Win64/EffectsBinary/Effects_Win64_SM50.arc` (897 shader records)
- `Win64/EffectsBinary/Effects2_Win64_SM50.arc` (1,824 shader records)
- `PlanetShaders/S1.arc` (51 shader records) and `PlanetShaders/*.csa` (209 raw DXBC)
- `EliteDangerous64.exe` embedded shader streams (5,314 records + 1 raw DXBC)

Six verification passes completed coverage across the corpus, historical
ED-UP HLSL, and multi-version EDHM packages:

1. **`cb1` reverse remap & cut-row sweep:** running all 8,155 stock blobs
   through `.agents/build-337337/shader_remap.cpp --reverse` produced `0`
   checksum/token errors and `0` ambiguity flags on every matched hash,
   reproducing 233 of 243 existing `shader_map.txt` pairs with `0`
   disagreements. Exhaustive sweeps across `cb0..cb4` row/scalar shifts
   (including single-cut, double-cut, and dynamic-indexed shaders, with
   `CUSTOMDATA` `0x35` and `DCL_OUTPUT_SIV` `0x67` parsed cleanly across all
   8,155 containers) confirmed the removed `cb1` row stays in `211..221`.
2. **Radar `cb2` scalar/packing shift proof:** Frontier repacked `cb2` across
   radar shaders in `Effects2_Win64_SM50.arc` (adding a scalar slot in radar
   PS `cb2` tails, repacking `cb2[2].xy -> cb2[1].zw` and `cb2[2].w -> cb2[2].x`
   in radar contact VS/PS pairs, and shifting `cb2[8..11] -> cb2[7..10]` in the
   radar local-key marker VS). Reversing the exact `cb2` layout delta resolves
   **11** stock radar shaders bit-for-bit (`10` newly pending + `1` `cb1+cb2`
   correction `CB53257EFE8B1696 -> 1DDFB30B70E72A50` now landed in PR #396
   `1fc26d2f`). All 7 resolved radar PSs simultaneously match both their 64-bit
   ED-UP FNV-1a-64 hash and their 64-bit 3Dmigoto FNV-1(0) hook hash.
3. **Radar disc VS interface-rewrite proof:** reversing the added
   `__USER_RADAR_LOCALKEY_COLOUR` output (`o0.xyz`), renumbering `o1 -> o0` and
   `o2 -> o1`, and restoring distance input `v1.w -> v1.x` on 672-byte
   build-337337 stock **`2A6B42C61152A2B2`** reproduces the 588-byte historical
   **`DF3503CD07F9B10C`** byte-for-byte via two independent synthesis routes
   (keeping `CB2[10]` and `ForwardColumns, 6` at `cb2[6..9]`).
4. **ED-UP patcher and historical HLSL reproductions:**
   - ED-UP's runtime shader patchers reproduced all 8 generated `engineVelocity`
     hashes bit-for-bit on build-337337 stock bytecode: the 5
     `engineVelocityPatchPs` hashes already in `shader_map.txt`, the pending
     `BCF75CEA37060EAE -> D04BB7D212805D01`, and both previously-absent on-foot
     body hashes (`B959D660CFF69FDF` → `engineVelocityPatchVsSkin` →
     `8CE395239A9E204B`; `634A942BBE49F2BD` + `B959D660CFF69FDF` →
     `engineVelocityPatchPs(skinExport=true)` → `8DC55B20CD9769FA`).
   - Compiling ED-UP's own historical August-2026 particle HLSL with
     `d3dcompiler_47.dll` (`main`, `vs_5_0`, flags `0/0`) reproduced **both**
     previously unfound `particle_fix.cpp` VS hashes bit-for-bit:
     `1FBA99C4911D7ACF` (`src/d3d11/flare_vs.h` `kFlareWorldVS` at commit
     `9db31a9c`, 4,800 bytes) and `DB113566B6A59C5B` (`src/d3d11/particle_vs.h`
     guarded `kParticleWorldVS` at commit `6ef98a48`, 7,300 bytes). Both declare
     `cb3[2]` (`pCam` / `pUp` — ED-UP's own world-up feed; none of build
     337337's 856 stock VSs declare or read `cb3`). Earlier `device_hook` dumps
     captured ED-UP's own replacement outputs and mistook them for stock
     variants.
5. **Multi-version EDHM `ShaderFixes` audit:** assembling overrides across EDHM
   v22.00, v22.02, v22.04, loose copies, and git history (calibrated bit-for-bit
   against `0D617929FED842F0 -> 4627DE2364DDE981` and `CAD1F585EDDC5641 ->
   19F93A94D2792964`) reproduced **18 of 19** EDHM hashes in the repo —
   including `A8570CC2875ECC7C`, `16F88966C091FC55`, `62FB9466E5F672F3`, and
   `EAA5F18F10533BD1` from EDHM v22.02 — leaving only `0D4329BDF65DE8F7` from
   an external 2026-10-15 capture.
6. **Secondary asset scan:** scanning all 108,417 `Win64/00..0f` asset files
   (including 55,145 nested streams up to 1 GiB) found `0` additional stock
   DXBC containers.

## Newly resolved shifted pairs (46 pure CB/patch pairs + 1 interface rewrite)

The 46 pure CB/patch pairs are staged in
`.agents/build-337337/shader_archive_pending.txt` (`OLD NEW source`, directly
readable by `.agents/build-337337/shader_apply_map.py`, all `ambiguous = false`).
Twenty of these 46 old hashes (`11` `cb1` + `9` `cb2`) appear in
`tools/flat_temporal_test/traces/*.bin`, so the follow-up code PR must append
all 46 pairs to `kTraceHashTo337337` and run `flat_temporal_test --trace-remap`.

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
| `6B8C26FAC5558C6C` | `04E1EB5F97868490` | 165 | `Effects2_Win64_SM50.arc` | `flat_projection_recipes.h` (PR #357 `0e263f04` adds `04E1` beside `6B8C`; collapse on apply) (+1 tools) |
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

### Proven stock interface rewrite (1, apply together with live PS companion)

Held out of `.agents/build-337337/shader_archive_pending.txt` because Frontier
added an output varying, which changes `srv_turret_hud_shader.h` signature C
and requires pairing with the live build-337337 radar disc PS companion:

| 334925 | 337337 | Stage | Source | Interface delta & code impact |
|---|---|---|---|---|
| `DF3503CD07F9B10C` | `2A6B42C61152A2B2` | VS | `Effects2_Win64_SM50.arc` | Adds `__USER_RADAR_LOCALKEY_COLOUR` (`o0.xyz`), renumbers `TEXCOORD` `o0->o1` and `SV_POSITION` `o1->o2`, moves distance input `v1.x->v1.w`; keeps `CB2[10]` and `ForwardColumns, 6`. Follow-up: update `holo_families.h:37` and `flat_projection_recipes.h:91` for both reported live PS roles (`109EC520C264F17A` SRV disc, `476BFE0758D13373` ship star stalk); update `srv_turret_math.h:223` and `srv_turret_hud_shader.h` signature C together for the SRV pair only. See the F6 report below. |

## Newly confirmed-unchanged hashes (22, pending confirmation)

Staged in `.agents/build-337337/shader_archive_unchanged.txt`. Fifteen match
build-337337 stock bytecode with `0` edits and `ambiguous = false`; seven match
EDHM `ShaderFixes/*.txt` overrides (five from installed v22.04 + two from
v22.02) whose bytecode and underlying stock build-337337 shaders both have `0`
edits. All 22 can be removed from `.agents/build-337337/unconfirmed_hashes.txt`
without changing source literals.

| Hash (unchanged on 337337) | Source | Primary `src/d3d11/` & `tools/` hits |
|---|---|---|
| `07B3F82100F29401` | `EliteDangerous64.exe` | `flat_runtime.cpp`, `flat_runtime_model.h` (+2 tools) |
| `143AAE0597E2F7BF` | `EliteDangerous64.exe` | `vr_hud_glow_math.h`, `vr_star_glow_math.h` (+9 tools) |
| `219323C8C025AD94` | `Effects_Win64_SM50.arc` | `ui_layer_math.h` (+1 tools) |
| `25D5F73A4616093B` | `Effects_Win64_SM50.arc` | `concourse_cull_core.h`, `eye_draw_snapshot.h` (+4 tools) |
| `2D8263CC54D55398` | `Effects_Win64_SM50.arc` | `flat_projection_recipes.h` (+1 tools) |
| `3D8442D2FC1DCADD` | `EliteDangerous64.exe` | `concourse_cull_core.h`, `flat_projection_recipes.h` (+1 tools) |
| `62FB9466E5F672F3` | EDHM v22.02 `1a696e8bae6eec02-ps.txt` (stock `63ABD86359B57D01`, `0` edits; v22.04 is `5F26E558A7CA0C50`) | `flat_projection_recipes.h` |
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
| `EAA5F18F10533BD1` | EDHM v22.02 `380822531cf1f3d4-ps.txt` (stock `E8948389387DA083`, `0` edits; v22.04 is `924FD06723B7FAB8`) | `flat_mono_frame.h` |
| `F2F872B191F656D5` | `Effects_Win64_SM50.arc` | `ui_depth.cpp`, `ui_layer_math.h` (+1 tools) |

## Historical ED-UP self-hashes in `src/d3d11/particle_fix.cpp` (2, not stock)

Both remaining `particle_fix.cpp` VS hashes were reproduced bit-for-bit by
compiling ED-UP's own historical August-2026 HLSL replacements with
`d3dcompiler_47.dll` (`main`, `vs_5_0`, flags `0/0`). Neither is a Frontier
stock shader (none of build 337337's 856 stock VSs declare or read `cb3`).
Do **not** map either to a stock hash; remove both from
`.agents/build-337337/unconfirmed_hashes.txt` and evaluate dead-entry cleanup
separately:

| Listed hash | Generating ED-UP HLSL | First commit | Emitted bytes | Underlying stock VS (`334925 -> 337337`) |
|---|---|---|---:|---|
| `1FBA99C4911D7ACF` | `src/d3d11/flare_vs.h` (`kFlareWorldVS`) | `9db31a9c` (2026-08-29) | 4,800 | `6041FD2D3D0164E1` → `06DFDD62A0DF8791` *(not a remap target)* |
| `DB113566B6A59C5B` | `src/d3d11/particle_vs.h` (guarded `kParticleWorldVS`) | `6ef98a48` (2026-08-23) | 7,300 | `EB787F983BC1F5A3` → `4F5EDD992B016C8D` *(not a remap target)* |

## Cross-check of already-mapped hashes (`development`, including PR #396 `1fc26d2f`)

All 243 pairs on `development` (230 pre-existing + 13 from PR #396 `1fc26d2f`,
merged at `06bc1cc0`) are **100% proven**:

- **233 / 243** are present in stock build-337337 archives and reverse-map via
  `cb1` with `0` disagreements and `0` ambiguity.
- **10 / 243** are `cb1+cb2`, ED-UP generated, or EDHM overrides — every one
  reproduced bit-for-bit:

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
| `CB53257EFE8B1696` | `1DDFB30B70E72A50` | `arc337337` | `Effects2_Win64_SM50.arc` `cb1+cb2` shift (2 `cb1` + 6 `cb2` edits; fixed in PR #396 `1fc26d2f`) |

## SRV turret literals (`src/d3d11/srv_turret_math.h`, 23 distinct hashes)

**23 of 23** literals now have a disposition: `22` are resolved or confirmed
unchanged bit-for-bit (`21` pure CB/unchanged + `1` proven interface rewrite
`DF3503CD -> 2A6B42C6`); the SRV disc role of `8C08EB252B0F6095` is reported
live as PS `109EC520C264F17A`. That role identification is not a byte-exact
reverse remap; see the F6 report below.

| Literal (`development` / PR #396 `1fc26d2f`) | Build-337337 hash | Reverse 334925 | Edits | Status |
|---|---|---|---:|---|
| `0465548F9DE478A3` | `0465548F9DE478A3` | `2CECEC3065EF0D4A` | 2 `b1` | already remapped & verified |
| `1DDFB30B70E72A50` | `1DDFB30B70E72A50` | `CB53257EFE8B1696` | 2 `b1` + 6 `b2` | remapped & verified in PR #396 `1fc26d2f` |
| `1989E6D3B405FDE0` | `85CA0AD783DA26B9` | — | 2 `b1` | newly resolved (pending) |
| `1E1C49DC51C0E509` | `17CAE5374E4920D6` | — | 6 `b2` | newly resolved (pending, `cb2`) |
| `3B3433E4FEBBC37B` | `1DDF92CA04191F82` | — | 5 `b2` | newly resolved (pending, `cb2`) |
| `44DDCDEBAEA137D8` | `363A5DBB96D238A9` | — | 4 `b2` | newly resolved (pending, `cb2`) |
| `59A23EE4E4F29063` | `59A23EE4E4F29063` | `A4D03619D631B186` | 2 `b1` | already remapped & verified |
| `5DAD41AA66757CE3` | `D3C1A35B5A0136EA` | — | 2 `b1` | newly resolved (pending) |
| `65861AC394D51526` | `C35DCD932351F64F` | — | 1 `b2` | newly resolved (pending, `cb2`) |
| `8C08EB252B0F6095` | `109EC520C264F17A` | — | — | reported live SRV disc role with VS `2A6B42C61152A2B2`; not a byte-exact historical remap; apply with signature C interface update |
| `8F0406C30FE7F2DC` | `8F0406C30FE7F2DC` | `5559BD94B6852E83` | 5 `b1` | already remapped & verified |
| `9611A454527F7FEB` | `9611A454527F7FEB` | `9611A454527F7FEB` | 0 | confirmed unchanged |
| `9A80F437CC6C9D3C` | `9A80F437CC6C9D3C` | `81216C77F90DEDD6` | 2 `b1` | already remapped & verified |
| `9B34C331902DC1ED` | `8D82BA2B60F10B95` | — | 3 `b2` | newly resolved (pending, `cb2`) |
| `A2965EC2931A39C8` | `2A24AB58F7A95816` | — | 31 `b1` | newly resolved (pending) |
| `B232077D472397FD` | `B232077D472397FD` | `C4B4B334B26E81A9` | 2 `b1` | already remapped & verified |
| `B4786E0A0B199285` | `B4786E0A0B199285` | `B4786E0A0B199285` | 0 | confirmed unchanged |
| `B932058F26B76691` | `B932058F26B76691` | `B932058F26B76691` | 0 | confirmed unchanged |
| `DF3503CD07F9B10C` | `2A6B42C61152A2B2` | `DF3503CD07F9B10C` | rewrite | proven interface rewrite (adds `RADAR_LOCALKEY_COLOUR` output; apply with live PS companion & signature C update) |
| `E6E29EE4A860F7BE` | `E6E29EE4A860F7BE` | `E95634B0F61D218F` | 2 `b1` | already remapped & verified |
| `EAB8A1C95A13FFBE` | `4BFF67D4B566EE0C` | — | 31 `b1` | newly resolved (pending) |
| `F8B8F9BD03EE64A5` | `F8B8F9BD03EE64A5` | `A888D51024D9798E` | 2 `b1` | already remapped & verified |
| `F98A4172A82672DD` | `F98A4172A82672DD` | `EA02FAC2BD6C643C` | 2 `b1` | already remapped & verified |

## Remaining open hashes from PR #396 (`1fc26d2f`)'s 84 (12 total)

Once the 72 resolved/classified entries (`45` pure CB/patch shifted + `1`
proven interface rewrite + `22` confirmed unchanged + `2` ED-UP self-hashes +
`2` reported live role identifications) are accounted for, **18 of the 20**
non-zero files in `.agents/build-337337/unconfirmed_hashes.txt` drop to `0`
(`concourse_cull_core.h`, `engine_velocity_families.h`,
`cockpit_glass_probe_core.h`, `flat_star_glow_math.h`, `flat_runtime.cpp`,
`holo_material.h`, `cockpit_glass_core.h`, `eye_tonemap_snapshot.h`,
`flat_dof_blur_math.h`, `flat_mono_frame.h`, `particle_fix.cpp`,
`ui_depth.cpp`, `ui_layer_math.h`, `eye_draw_snapshot.h`,
`eye_panel_snapshot.h`, `flat_forward_light.h`, `vr_hud_glow_math.h`,
`holo_families.h`). Only **2** files retain open entries
(`flat_projection_recipes.h`, `flat_ui_layer_math.h`). This is classification
accounting; the reference-only PR does not apply source or pending-list edits.

### Non-stock EDHM overrides awaiting EDHM's 337337 update (12 hashes, 2 files)

Eleven of twelve are byte-exact matches to EDHM v22.02/v22.04 `ShaderFixes/*.txt`
overrides; only `0D4329BDF65DE8F7` is from an external 2026-10-15 capture.
(The 7 EDHM hashes whose override and underlying stock shaders are both
unchanged on 337337 are listed in the unchanged table above.)

| File | Line (PR #396) | Hash | EDHM `ShaderFixes` file & build-337337 status |
|---|---:|---|---|
| `src/d3d11/flat_projection_recipes.h` | L92 | `76BF170A625F18E3` | `c96ccbcb35950166-ps.txt` (radar disc PS; underlying stock interface rewritten) |
| `src/d3d11/flat_projection_recipes.h` | L93 | `02CC981DF36257C3` | `0f80d300a37639f3-ps.txt` (radar disc PS; underlying stock interface rewritten) |
| `src/d3d11/flat_projection_recipes.h` | L154 | `EC998602427115F3` | `a555a6cdc80553e3-ps.txt` (hooks `cb2`-shifted stock `0C8FCDB6A3BECCE6 -> 49BD3C06FF10CF20`) |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8570CC2875ECC7C` | v22.02 `c4f04894e3f6ae79-ps.txt` (`b1` shift predicts **`0AB01B903126624A`**, 2 edits; hooks `EA02FAC2 -> F98A4172`, new 3dm `c99fe0e26fb7d976`; v22.04 is `CEB005EBB3BC59D9`) |
| `src/d3d11/flat_projection_recipes.h` | L392 | `A8A8C196617726EA` | v22.02/v22.04 `9798f7cba8194a6c-ps.txt` (`b1` shift predicts **`8D81E5613F993F0D`**, 2 edits; hooks `E95634B0 -> E6E29EE4`, new 3dm `b8091a679addbe1b`) |
| `src/d3d11/flat_projection_recipes.h` | L394 | `16F88966C091FC55` | v22.02 `b4523c39a461fd35-ps.txt` (`b1` shift predicts **`DDC8489991D03E62`**, 27 edits; hooks `A2965EC2 -> 2A24AB58`, new 3dm `3e934d97cbcd7307`; v22.04 is `134D967A180B4BE1`) |
| `src/d3d11/flat_projection_recipes.h` | L397 | `289C3EA6EA3EFAF9` | `d5838a28179d8e0d-ps.txt` (hooks `cb2`-shifted stock `F321711CF47EB970 -> 93834CF07473437C`) |
| `src/d3d11/flat_projection_recipes.h` | L398 | `0FAE3495E01DE787` | `2b803276d219086b-ps.txt` (hooks `cb2`-shifted stock `65861AC394D51526 -> C35DCD932351F64F`) |
| `src/d3d11/flat_projection_recipes.h` | L400 | `5270C41523EAF95A` | `b1f29dc866cb17fa-ps.txt` (hooks `cb2`-shifted stock `1E1C49DC51C0E509 -> 17CAE5374E4920D6`) |
| `src/d3d11/flat_projection_recipes.h` | L401 | `4F39912FEED610E2` | `97e6b9ff825cb157-ps.txt` (hooks `cb2`-shifted stock `3AD8AABF289A1D8E -> 58EB965B872A735B`) |
| `src/d3d11/flat_projection_recipes.h` | L402 | `9FDA9FAB05B654BD` | `5d106a121c0a90bc-ps.txt` (hooks `cb2`-shifted stock `3B3433E4FEBBC37B -> 1DDF92CA04191F82`) |
| `src/d3d11/flat_ui_layer_math.h` | L123 | `0D4329BDF65DE8F7` | External 2026-10-15 reporter EDHM tone PS (`kFlatUiSourceTonePsEdhm`); not present in EDHM v13.4–v22.04 or git history. Stock `E8948389387DA083` (`380822531cf1f3d4`) and all known EDHM variants of it have `0` `cb1` edits on 337337. |

## Reported live F6 role identifications (2026-12-10, 2 historical hashes)

[ProbabilityEngineer's live build-337337 F6
report](https://github.com/characterecho-sean/ed-unofficial-patch/pull/398#issuecomment-7587890693)
identifies the roles from ship cockpit captures with an arrival star on the
radar and SRV driver-seat captures with contacts. These are attributed reported
live draw pairs, not our own patch flight or byte-for-byte reverse remaps. The
raw captures have not been independently replayed. The exact four stock hashes,
stages and byte sizes are already in the static catalog; live evidence supplies
the role and pairing, not historical byte identity.

| File | Line (PR #396) | Historical hash | Reported live role and follow-up |
|---|---:|---|---|
| `src/d3d11/flat_projection_recipes.h` / `srv_turret_math.h` | L92 | `8C08EB252B0F6095` | **Two PS roles**, both paired with VS `2A6B42C61152A2B2`: SRV disc **`109EC520C264F17A`** (`n=6, i=2`, before `363A5DBB/1DDFB30B` and `8D82BA2B/1DDF92CA`), and ship star stalk **`476BFE0758D13373`** (`n=6, i=2`, before `BF08C010/58EB965B` and the star icon). Flat projection needs both PS hashes; turret signature C needs only the SRV pair and a simultaneous VS/PS interface update. |
| `src/d3d11/holo_families.h` | L35 | `F8D8A92E96419901` | `kHoloIconCore` is **VS `855D6B4132A573C7`**, paired with **PS `A7D3B388586A8A90`** (`n=6, i=1`, arrival star in range, after `2A6B42C6/476BFE07` and `BF08C010/58EB965B`). `A7D3B388586A8A90` is a companion PS, neither a second VS nor a proven remap of historical PS `16196F69ADE35E77`. |

The report also corroborates the staged radar pairs `BF08C0104A38A843` /
`58EB965B872A735B` (ship), and `363A5DBB96D238A9` / `1DDFB30B70E72A50`,
`8D82BA2B60F10B95` / `1DDF92CA04191F82`, `9611A454527F7FEB` /
`17CAE5374E4920D6`, `B932058F26B76691` / `C35DCD932351F64F`, and
`8F0406C30FE7F2DC` with either `F98A4172A82672DD` or `E6E29EE4A860F7BE` (SRV),
reporting zero unclassified draws in those captures.

Keep the role identifications outside `shader_archive_pending.txt`: its pure
CB/patch pairs support one-to-one substitution, whereas the disc/stalk roles
require a one-to-many recipe change and an interface update. Implement and
validate these in a separate code PR, then fly the changed ship and SRV paths.

## Trace-only `cb1` remaps and external live corroboration (7 pairs)

While `.agents/build-337337/shader_archive_pending.txt` (`46` pairs) and
`.agents/build-337337/shader_archive_unchanged.txt` (`22` hashes) stay scoped
to the actionable follow-up code-PR delta, the full reference tables now cover
every shader hash in ED-UP and in the game:

- `docs/build-337337-hash-changes.md` lists all `489` ED-UP-referenced hashes,
  including all `150` pre-existing confirmed-unchanged `src/` hashes (`143`
  stock + `2` EDHM `t120` overrides on `development` + `5` stock confirmed in
  PR #396 `1fc26d2f`), `3` tools-code-only unchanged hashes, `22` newly
  confirmed unchanged hashes, `290` `shader_map`/pending shifted pairs, `7`
  trace-only shifted PS pairs, `15` non-stock hashes, and `2` historical hashes
  now resolved by reported live roles. The four newly annotated stock hashes do
  not change the `489` historical ED-UP-reference total.
- `docs/build-337337-stock-shaders.md` catalogs all `8,155` unique stock
  build-337337 DXBC shaders (`856` VS, `6,606` PS, `693` CS) across
  `EliteDangerous64.exe`, `Effects_Win64_SM50.arc`, `Effects2_Win64_SM50.arc`,
  `S1.arc`, and `PlanetShaders/*.csa`.

Before the F6 report above, cross-checking an external modder's live
build-337337 PS capture report (earlier 2026-12-10 audit) (`164` hashes: `17`
named + `147` additional) against the `8,155`-shader stock corpus yields:

- **164 / 164 exact hash and byte-size matches** (all stock PS, `0` missing
  from the corpus, `0` size mismatches; `141` reverse unchanged and `23`
  reverse via `cb1` with `0` ambiguity).
- **Zero production `src/` retarget gaps:** of the `17` named live PS hashes
  (all unchanged on 337337), `9` were already named unchanged in ED-UP `src/`
  before PR #396, `1` (`015EF9349EC097E8`) is confirmed unchanged in PR #396
  (`1fc26d2f`), and `7` are not referenced by ED-UP (all `17` are cataloged in
  `docs/build-337337-stock-shaders.md` with `edbf_live`). Of the `147`
  additional live PS hashes, `26` are active unchanged `src/` literals (`25` on
  `development` + `AC3CE66FBAF0FA9A` in PR #396), `1` (`912477AEF6958379`) is
  named in `src/d3d11/srv_turret_math.h:22` comment and `tools/`, `4` more have
  tools-only textual references, and `18` appear unchanged in binary replay
  traces.
- **Earlier radar live corroboration (non-resolving in that report):**
  `B22AD6DAB490AB5F` (`1,400` bytes, `Effects2_Win64_SM50.arc`,
  `cb1[91]/cb2[10]`, inputs naming `__USER_RADAR_LOCALKEY_*`, unchanged)
  appears in the reported live PS list, corroborating a static radar candidate
  without supplying a paired VS or resolving `8C08EB252B0F6095` /
  `F8D8A92E96419901`. Bounded `cb0..cb3` sweeps (`741,115` candidate
  evaluations) and production-patcher checks (`12,113` distinct outputs) across
  all `147` hashes produced `0` hits on `8C08EB252B0F6095`, `F8D8A92E96419901`,
  `16196F69ADE35E77`, or `0D4329BDF65DE8F7`.
- **Stale VS / `b1` cross-check:** `68DDDEF04D9894AF -> 31CB1843F539317A` and
  `F7A6E916F14A3B1A -> A939F527831BDC9B` (`9` `b1` edits each, already on
  `development`) are confirmed stale in 337337; `DED8796049C7BB4A` (`268`
  bytes, no CB, `t0/s0`) is confirmed unchanged and already named in ED-UP; the
  reported `cb1` shrink (`5376 -> 5360` bytes, `336 -> 335` rows, row `227 ->
  226`, shift starting around row `219`) agrees with the existing `211..221`
  cut interval in `docs/build-337337.md` without narrowing it.
- **7 newly proven trace-only `cb1`-shifted PS pairs:** seven of the `23`
  `cb1`-shifted live PSs reverse to old build-334925 hashes present only as
  recorded PS fields in `tools/flat_temporal_test/traces/*.bin` (`174` saved
  events total, all with the `Supported` flag clear, zero `src/` hits). They
  are kept separate from `.agents/build-337337/shader_archive_pending.txt`
  (`46` `src/` pairs) so a follow-up trace-normalization pass can include them
  in `kTraceHashTo337337` if full trace normalization is desired:

| Before (334925) | After (337337) | `b1` edits | Source | Saved trace events (`tools/flat_temporal_test/traces/`) |
|---|---|---:|---|---|
| `4535ED6B17D6E4E7` | `EEE377DE046FCC5F` | 2 | `Effects_Win64_SM50.arc` | `2` unsupported events (`1` file) |
| `6C416587F7C22B97` | `555B4FBC12BDF3CB` | 2 | `Effects2_Win64_SM50.arc` | `62` unsupported events (`11` files) |
| `A122B5117FEDDEBE` | `E10AC234042E303A` | 4 | `Effects2_Win64_SM50.arc` | `53` unsupported events (`1` file) |
| `BBCE5387EBD6D8B1` | `B7134EBEFCBDC1DD` | 4 | `Effects2_Win64_SM50.arc` | `28` unsupported events (`4` files) |
| `CCE27E3C3850984F` | `99292F464D9D12AE` | 4 | `Effects2_Win64_SM50.arc` | `16` unsupported events (`4` files) |
| `E1C6F68FB5CA11A9` | `F11C368ECCDBB9D8` | 4 | `Effects2_Win64_SM50.arc` | `8` unsupported events (`4` files) |
| `F694F4DF8F988FAF` | `4C33A49811CA08C6` | 4 | `Effects2_Win64_SM50.arc` | `5` unsupported events (`1` file) |

## Applying the pending hashes in a follow-up code PR

PR #396 (`1fc26d2f`) is merged into `development` at `06bc1cc0`. The separate
follow-up code PR should:

1. Apply `.agents/build-337337/shader_archive_pending.txt` (46 pure CB/patch
   pairs) across `src/` and `tools/` (note `.agents/build-337337/shader_apply_map.py`
   holds `srv_turret*` and `native_on_foot*` by default, so update
   `srv_turret_math.h`, `srv_turret_hud_shader.h`, `native_on_foot_f115.h`,
   and `tools/srv_turret_hud_test/` explicitly for the turret/HUD hashes). If
   PR #357 (`0e263f04`) has merged, collapse `flat_projection_recipes.h:172`
   from `ps == 0x6B8C26FAC5558C6Cull || ps == 0x04E1EB5F97868490ull` to
   `ps == 0x04E1EB5F97868490ull` instead of duplicating `04E1`.
2. Update `flat_projection_recipes.h:155` and
   `tools/flat_temporal_test/flat_projection_recipe_tests.h:106` so
   `1EEA0A40E001BB7A` (remapped from `24214E7C45496BE0`) patches
   `ForwardColumns, 7` (`cb2[7..10]`) instead of `8`.
3. Append all 46 pairs to `.agents/build-337337/shader_map.txt` and to
   `kTraceHashTo337337` in `tools/flat_temporal_test/flat_temporal_test.cpp`
   (plus optionally the 7 trace-only PS pairs above if normalizing
   unsupported saved trace events as well), then run
   `flat_temporal_test --trace-remap tools\flat_temporal_test\traces`.
4. Account for the 72 resolved/classified hashes (`45` shifted from
   `unconfirmed_hashes.txt` + `22` confirmed unchanged + `2` dead August-2026
   ED-UP self-hashes `1FBA99C4911D7ACF` / `DB113566B6A59C5B` + `1` proven
   interface rewrite + `2` reported live role identifications). Remove their
   entries from `.agents/build-337337/unconfirmed_hashes.txt` as the relevant
   source updates land, update `docs/build-337337.md`,
   and remove the staged `shader_archive_pending.txt` and
   `shader_archive_unchanged.txt` files once folded into `shader_map.txt`.
5. Apply the reported live roles separately from the pure CB map: flat
   projection needs VS `2A6B42C61152A2B2` with both SRV disc PS
   `109EC520C264F17A` and ship star-stalk PS `476BFE0758D13373`;
   `srv_turret_math.h` / signature C needs only the SRV pair, with the
   VS/PS interface updated together. Update `kHoloIconCore` to VS
   `855D6B4132A573C7`, keeping PS `A7D3B388586A8A90` as its reported companion.
   Validate the code PR through the full native Windows build and a patch
   flight covering ship radar with an arrival star and SRV radar with contacts.
