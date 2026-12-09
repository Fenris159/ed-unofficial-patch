# PR 2 (#361): feat(upscaler): drive exact flat render scales (Quality 0.67x, Balanced 0.58x)

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `feat/upscaler/flat-exact-render-scales` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Allow flat-profile upscaling to drive NVIDIA/AMD/Intel standard render ratios (`0.67x` Quality, `0.58x` Balanced, `0.50x` Performance, `0.33x` Ultra Performance, `1.00x` Native AA) directly rather than relying solely on Elite's coarse `0.75x` Supersampling step (-27% input pixels at Quality).

## DX11 -> DX12 Transfer Contract

~85% transfers directly to Cobra DX12 (ratio table, negotiation, UI scaling, and config/menu are API-agnostic; only the Cobra render-scale injection site would retarget if Cobra changes sizing on DX12).

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | #360 | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | **#361 (this PR)** | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | #363 | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 5 | #364 | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | #365 | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- `src/d3d11/vr_ssaa_hold.h` / `src/d3d11/vr_ssaa_hold.cpp` / `src/d3d11/vr_ssaa_hold_math.h` (single owner of Cobra's Supersampling field, setter/getter hooks, and settings-copy relay)
- `src/d3d11/ui_panel_scale.cpp` (panel scale factor math)
- `src/d3d11/flat_dlss_negotiate.h` (backend negotiation and floor clamping)
- `src/d3d11/menu.cpp`, `src/common/flat_profile_keys.h`, `edup.ini`

## Config / Policy Gate (`CONTRIBUTING.md`)

- Confirm the user-facing flat scale key name and values (default preserving existing game Supersampling) in a tracking issue first (`CONTRIBUTING.md`).
- CODEOWNERS impact: **No**

## Explicit Non-Goals

- Do not alter VR `HMD Image Quality` behavior or `vr_ssaa_hold`'s VR `1.0` hold contract.
- Do not modify DLSS presets (PR 1) or flat draw-path CPU overhead (PR 3).

## Validation & Flight Checklist

- [ ] Red-before-green pure unit tests in `vr_ssaa_hold_math` / `flat_dlss_negotiate` covering every ratio, profile switch, and restore-on-off route.
- [ ] Full `Native Windows build` CI workflow (`.github/workflows/release.yml`).
- [ ] Flat flight verifying `2293x960 -> 3440x1440` (or equivalent `0.67x` display ratio) with sharp `fix.ui_quality = 100`.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
