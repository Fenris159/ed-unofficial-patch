# PR 5 (#364): feat(xess): decouple XeSS Frame Generation from XeSS-SR for all flat upscalers

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) via `refactor/dx12/shared-fg-host-bridge` and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `feat/xess/decouple-fg-from-xess-sr` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Allow `fix.xess_frame_generation` (with `#341` HUD-less + UI texture composition and `#351` off-screen motion preserved) to run alongside DLSS/DLAA, FSR 3, FSR 4, and TAA on the flat profile via the shared DX12 FG host from PR 4.

## DX11 -> DX12 Transfer Contract

~95% transfers directly to Cobra DX12: XeSS-FG runs natively on `IFgBackend` (Layer 1) and consumes native DX12 color, HUD-less, UI texture, depth, and motion without XeSS-SR.

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | #360 | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | #361 | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | #363 | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 5 | **#364 (this PR)** | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | #365 | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- `src/d3d11/xess_fg.cpp` (accept motion + depth from `FgHost` / `fg_d3d11_feeder` when non-XeSS upscaler is active; keep zero-copy tag path when XeSS-SR runs)
- `src/d3d11/flat_mono_resolve.cpp` (publish D3D11 motion + depth + camera to `FgHost` for every active temporal mode)
- `src/d3d11/flat_runtime.cpp` (broaden `keepOffscreenMotion` gate from `Xess`-only to any non-`Off` temporal mode when FG is active)
- `src/d3d11/device_hook.cpp`, `src/d3d11/menu.cpp`, `src/installer/plan.cpp` (lift `temporal_aa == xess` launch/menu/staging gates; keep `temporal_aa = off` dimmed)

## Config / Policy Gate (`CONTRIBUTING.md`)

- Keep `fix.xess_frame_generation` and `fix.xess_generated_frames` intact (do not rename/remove without prior issue consensus per `CONTRIBUTING.md`).
- CODEOWNERS impact: **Only if `tools/package_native.py` changes**

## Explicit Non-Goals

- Do not add NVIDIA DLSS-G (PR 7) or AMD FSR-FG (PR 9) here.
- Do not lift the Borderless/Windowed or non-Intel `2x` hardware cap inside `libxess_fg.dll`.

## Validation & Flight Checklist

- [ ] Red-before-green updates to `tools/flat_sharpen_test`, `tools/menu_policy_test`, `tools/installer_test`, and `tools/launcher_test` verifying FG allowed for DLSS/FSR3/FSR4/TAA and still dimmed for `off`.
- [ ] Full `Native Windows build` CI workflow.
- [ ] Flat Borderless flights on DLSS + XeSS-FG (`2x`) and FSR 3/4 + XeSS-FG (`2x`) verifying HUD HOLD/FOLLOW, on-foot replay, and clean exclusive-fullscreen pause.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
