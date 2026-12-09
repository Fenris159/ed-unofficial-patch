# VR right-eye occlusion culling (MOC slot 1)

## Status

- **State (2026-12-09): OPEN -- retargeted to 337337 on `fix/vr/occlusion-right-eye-slot` (PR #356), awaiting VR headset flight.**
- **Origin:** Discovered while investigating GitHub issue #343 (`edvr-logs-20261207-112905.zip`, ED-UP `v0.23.0` `6B025D2A`, Elite build `334925`, RTX 3090, SteamVR/OpenXR `2468x2740`/eye). That bundle ruled out ED-UP station/concourse culling (`fix.optimized_stations = off`, `diag.concourse_cull = auto: off`, `fix.skip_rooms_behind_doors = off`, `0` vertex-resync repairs over `12,609,006` flushes) and led to auditing Elite's own `RenderOcclusionSystem` (Intel MaskedOcclusionCulling). The flat+VR Fleet Carrier doorway exemption is tracked separately in PR #355; this arc covers Elite's VR-only stereo occlusion bug.
- **Root cause (337337):** In VR stereo, `occ_update` (the bound site) already allocates, clears, and rasterizes Intel MOC buffers for both eyes (`slot 0` = `MainView_Primary` left eye, `slot 1` = `MainView_Secondary` right eye) and copies each eye's `0x2F0`-byte camera block into `occSys + slot * 0x2F0 + 0x1DD0`. Two query-side bugs leave `slot 1` unused:
  1. The inspected main-view mapper tests the low two descriptor bits and `mapViewMaskToOccSlot` (the bound site) returns `0` for any mask with `(edx & 3) != 0`, with no return path for `1`. Every right-eye query tests against the left eye's MOC buffer (`slot 0`).
  2. All three occlusion test routines (`TestMinMaxAABB` the bound site, `TestBox` the bound site, `TestAABB` the bound site) branch on `slot == 0` instead of `slot < 2` when selecting perspective `Proj8` (the bound site) vs orthographic `Proj8_nonzero` (the bound site).
- **Proven matrix path:** `Proj8` is a pure 4-argument SIMD helper `(outCorners=rcx, outW=rdx, inCorners=r8, mat4x4=r9)` with no slot or global reads; all three callers index `occSys + slot * 0x2F0 + 0x1DD0` for `r9` before the branch and pass `slot` into `backend->TestRect` (`[rax + 0x50]`) after it (details below).
- **What ships:** `src/d3d11/vr_occlusion_eye_core.h`, `src/d3d11/vr_occlusion_eye_hook.h/.cpp`, `tools/vr_occlusion_eye_test/vr_occlusion_eye_test.cpp` (`:rig_vr_occlusion_eye_test`). Guarded by `fix.vr_right_eye_occlusion = on | off` (VR-only, default `on`, live toggle in `edup.ini` and the F8 Fixes page). Stands down cleanly on flat-only installs or unknown builds.
- **Ruled out:** `fix.optimized_stations`, `diag.concourse_cull`, `fix.skip_rooms_behind_doors`, and stale vertex buffers (all off or zero in the `#343` reproduction log). Also ruled out: distinguishing eyes via `[RenderView + 0x18]` bit `0x2` (both `MainView_Primary` and `MainView_Secondary` share bit `0x1`; their unique 64-bit `viewBit` at `[RenderView + 0x8E0]`, copied to `[cullView + 0x570]`, distinguishes them).
- **Retarget evidence:** All nine pins and 13 layout constants were checked against the 337337 executable. Three projector-call displacements changed. The binding table is in [build-337337.md](build-337337.md); private decompilations are not published. Bit-31 safety and runtime stereo behavior remain open.
- **Next flight:** VR headset flight on build `337337` confirming: (a) `vr occlusion eye: first VR stereo frame routed right eye (viewBit 0x...) to MOC slot 1`, (b) 10-minute heartbeat showing `MinMax=1, Box=1, AABB=1`, (c) live `fix.vr_right_eye_occlusion = on` vs `off` comparison in front of Fleet Carrier bulkheads, doorways, and station geometry with no right-eye popping or missing geometry.

## Root cause (build `337337`)

Elite's software occlusion system (`RenderOcclusionSystem`) wraps Intel MaskedOcclusionCulling (`RenderOcclusionMaskedBackend`, constructed at the bound site) with 10 fixed slots (`stride 0xA0`, slot-ready flag at `backend + slot * 0xA0 + 0xC0`):

- `slot 0`: `MainView_Primary` (left eye in VR, sole main view in flat).
- `slot 1`: `MainView_Secondary` (right eye in VR).
- `slots 2..9`: shadow cascades (orthographic views).

In VR stereo, the rasterization side already handles both eyes:

- `occ_update` (the bound site) loops over both main views (`viewMgr + 0x90` and `viewMgr + 0x98`, reading each `RenderView` at `wrap + 0x48` and its unique 64-bit `viewBit` at `rv + 0x8E0`), copies each view's `0x2F0`-byte camera block into `occSys + slot * 0x2F0 + 0x1DD0`, ORs each view's `viewBit` into `[occSys + 0x68]`, and synchronously calls `backend->BeginView(slot)` (`[r10 + 0x38]`), which sets `*(uint8_t*)(backend + slot * 0xA0 + 0xC0) = 1`.
- The inspected `BeginView` and `occ_update` paths compare `slot < 2` for perspective main views. The older cull-job and helper witnesses were not re-verified on 337337.

The query side breaks stereo in two places:

1. **Main-view masks map to `slot 0`.** The older investigation found a shared pass descriptor for the two main views; live equality of those masks on 337337 remains unverified. `mapViewMaskToOccSlot` (the bound site) tests `dl & 0x3` and immediately returns `0`, with no branch capable of returning `1`. Every right-eye occlusion query therefore projects and tests against `slot 0` (the left eye's buffer), causing stereo-disparity false occlusion culls in the right eye near occluder edges.
2. **All three occlusion test functions treat `slot != 0` as orthographic.** `TestMinMaxAABB` (the bound site), `TestBox` (the bound site), and `TestAABB` (the bound site) test `slot == 0` (`test ebx, ebx` / `test edi, edi`) to choose between perspective `Proj8` (the bound site) and orthographic `Proj8_nonzero` (the bound site). These three sites are the only callers of `Proj8_nonzero` in build `337337`. Returning `slot 1` without also routing `slot == 1` to `Proj8` would project right-eye bounds through the orthographic shadow path.

## Proof that `Proj8` uses slot 1's own matrices

A natural concern when redirecting `slot == 1` from `Proj8_nonzero` to `Proj8` with unmodified arguments is whether `Proj8` reads slot 0's matrices internally. Inspection of build `337337` confirms it does not:

1. **`Proj8` (the bound site) is a pure 4-argument SIMD helper.** It takes `(outCorners=rcx, outW=rdx, inCorners=r8, mat4x4=r9)`. It loads the 8 input box corners from `[r8 + 0x00..0x70]` and the 4 rows of the 4x4 matrix from `[r9 + 0x00..0x30]`, transforms the 8 corners with perspective division (`1/w`), writes the 8 projected corners to `[rcx + 0x00..0x70]`, and writes the clip-space `w` vectors to `[rdx]`. It reads no global camera state, no `occSys`, and no slot index. The only difference between `Proj8` and `Proj8_nonzero` (the bound site) is perspective divide vs orthographic projection; both consume the exact same four register arguments.
2. **Every caller populates `occSys + slot * 0x2F0 + 0x1DD0` per slot during `occ_update`.** At the bound site, `occ_update` computes `rax = slot * 0x2F0`, `rcx = occSys + slot * 0x2F0 + 0x1DD0`, and copies that slot's camera struct (view matrix at `+0x170..0x1A0`, projection matrix at `+0x1B0..0x1E0`, view-projection matrix at `+0x1F0..0x220`) for every active slot, including `slot 1` (`MainView_Secondary`).
3. **All three callers index `cam = occSys + slot * 0x2F0 + 0x1DD0` before the `slot == 0` branch and pass `slot` to the MOC backend after `Proj8` returns:**
   - **`TestMinMaxAABB` (the bound site):** `slot` is held in `ebx` (`occSys` in `rdi`). At the bound site, it computes `rcx = rbx * 0x2F0`, `rsi = rcx + rdi + 0x1DD0`, refreshes `cam->viewProj` if dirty (the bound site), and sets `r9 = rsi + 0x1F0` (slot `ebx`'s `viewProj`). After `Proj8` returns, at the bound site, it passes `edx = ebx` (`slot`) to `backend->TestRect` (`[rax + 0x50]`).
   - **`TestBox` (the bound site):** `slot` is held in `ebx` (`occSys` in `rdi`). At the bound site, it computes `rcx = rbx * 0x2F0`, `rsi = rcx + rdi + 0x1DD0`, refreshes `cam->viewProj` if dirty, multiplies the OBB's world matrix by slot `ebx`'s `viewProj` (`[rsi + 0x1F0..0x220]`) into `[rsp + 0x20..0x50]`, and sets `r9 = rsp + 0x20` (OBB-to-clip for `slot`). After `Proj8` returns, at the bound site, it loads `rcx = [rdi + 0x60]` (`backend`) and `edx = ebx` (`slot`) for `backend->TestRect` (`[rax + 0x50]`).
   - **`TestAABB` (the bound site):** `slot` is held in `edi` (`occSys` in `rsi`). At the bound site, it computes `rcx = rdi * 0x2F0`, `rbx = rcx + rsi + 0x1DD0`, transforms the AABB center by slot `edi`'s view matrix (`[rbx + 0x170..0x1A0]`), builds the 8 view-space corners, refreshes `cam->proj` if dirty (the bound site), and sets `r9 = rbx + 0x1B0` (slot `edi`'s `proj`). After `Proj8` returns, at the bound site, it passes `edx = edi` (`slot`) to `backend->TestRect` (`[rax + 0x50]`).

Forwarding `slot == 1` to `Proj8` with untouched registers therefore projects right-eye bounds using the right eye's own view and projection matrices and tests the resulting screen rectangle against the right eye's own MOC buffer (`slot 1`).

## Patch design and off switch

1. **Identity and pin gate:** Requires the 337337 PE identity in `vr_occlusion_eye_core.h`, and exact byte matches at all 9 sites (`occ_update`, `copyCullView`, `copyCullView` `+0x688`/`+0x570` copy block, `mapViewMaskToOccSlot`, all three `Proj8_nonzero` branches, `Proj8`, and `Proj8_nonzero`). Any mismatch or flat-only install scope stands down with zero bytes patched.
2. **W^X near-module allocation:** One 8 KiB allocation within +/-2 GiB of `mapViewMaskToOccSlot`. Page 0 holds the two 44-byte `CodeHook` relays and four x64 stubs and is sealed `PAGE_EXECUTE_READ` before any inline patch is written. Page 1 stays `PAGE_READWRITE` for the three 1-byte `slot1PerspSeen` telemetry flags so RIP-relative stores stay within 4 KiB.
3. **Right-eye tagging via unused bit 31:** Auditing every reader of `[cullView + 0x688]` across the renderer and culling code confirms only bits `0`, `3`, `4..14`, and `19` are read; bit 31 (the bound call operands) is unused.
   - `occUpdateDetour` verifies after each frame's update that `fix.vr_right_eye_occlusion` is `on`, VR is active, `backend + 0x160 == 1`, `rightBit != 0 && rightBit != leftBit`, and `(occActiveMask & rightBit) != 0`, publishing `rightBit` (or `0` otherwise).
   - `copyCullViewDetour` tags `[cullView + 0x688] |= 0x80000000` only when `[cullView + 0x570] == rightBit` and flags are a main view (`(flags & 0x3) != 0 && (flags & 0x7FF0) == 0`).
4. **Live off switch (`fix.vr_right_eye_occlusion = on | off`):** Read at startup in `vrOcclusionEyeInstall` and polled once a second in `vrOcclusionEyePoll`, exposed in `edup.ini` under `[fix]` and on the F8 Fixes page (`Right-eye occlusion culling`). Setting it to `off` immediately closes `g_relayGate` (`0`) and clears `g_liveRightBit` (`0`), stopping all bit-31 tagging so `mapViewMaskToOccSlot` returns `0` and all three `Proj8_nonzero` stubs forward straight to `Proj8_nonzero` (identical to stock behavior, no restart needed).
5. **Independence from PR #355:** PR #355 hooks `TestBox` entry (the bound site), `TestSphere` entry (the bound site), and `kinematic_eval_hook`. This PR hooks `occ_update`, `copyCullView`, `mapViewMaskToOccSlot`, and only the three 4-byte `call Proj8_nonzero` operands mid-body (the bound call operands). Zero byte overlap.

## Flight verification checklist

Before merging PR #356, fly a VR headset session on Elite build `337337` and record headset, VR runtime (OpenVR / Oculus LibOVR / OpenXR), and per-eye render resolution:

1. Confirm install line: `vr occlusion eye: installed (build 337337 ...); fix.vr_right_eye_occlusion = on (...)`.
2. Confirm first-frame routing line: `vr occlusion eye: first VR stereo frame routed right eye (viewBit 0x...) to MOC slot 1`.
3. Confirm 10-minute heartbeat shows non-zero `stereo frames`, non-zero `right-eye cull views tagged`, and `slot-1 perspective Proj8 reached (MinMax=1, Box=1, AABB=1)`.
4. Toggle `fix.vr_right_eye_occlusion` live between `on` and `off` in the F8 Fixes page while viewing Fleet Carrier corridor bulkheads, doorways, and station geometry in VR; confirm no right-eye popping, holes, or missing geometry when `on`.
