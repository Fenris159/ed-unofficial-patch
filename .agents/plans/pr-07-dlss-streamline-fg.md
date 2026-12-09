# PR 7 (#366): feat(dlss): add NVIDIA Streamline DLSS-G frame generation backend on shared DX12 host

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) via `refactor/dx12/shared-fg-host-bridge` and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `feat/dlss/streamline-dlss-g-frame-gen` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Implement NVIDIA DLSS-G (`2x` on RTX 40-series, `2x`/`3x`/`4x` Multi-Frame Generation on RTX 50-series) as an `IFgBackend` on the pure-DX12 Layer 1 host from PR 4, with HUD-less + UI texture separation and clean proxy/interposer isolation.

## DX11 -> DX12 Transfer Contract

~95% transfers directly to Cobra DX12: built purely on PR 4's DX12 `IFgBackend` interface so switching Cobra to DX12 drops the D3D11 feeder with no backend rewrite.

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | #360 | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | #361 | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | #363 | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 5 | #364 | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | #365 | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | **#366 (this PR)** | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- New `src/d3d11/dlss_fg_backend.h/.cpp` implementing `IFgBackend` via Streamline (`EDVR_HAVE_STREAMLINE`)
- `src/d3d11/menu.cpp`, `src/common/flat_profile_keys.h`, `edup.ini`, `src/installer/plan.cpp`
- Reflex/PCL coordination seam with upstream PR `#271` (`native_reflex.*`) so two Reflex sleep loops never double-pace

## Config / Policy Gate (`CONTRIBUTING.md`)

- Agree on multi-backend FG config keys (`fix.frame_generation` vs `fix.xess_frame_generation` backward compatibility) in a tracking issue before finalizing (`CONTRIBUTING.md`).
- CODEOWNERS impact: **Only if `tools/package_native.py` changes**

## Explicit Non-Goals

- Do not let `sl.interposer.dll` hook Elite's D3D11 device or disrupt EDHM/ReShade proxy chaining.
- Do not break RTX 20/30, AMD, or Intel GPUs (must capability-gate and fail open cleanly).

## Validation & Flight Checklist

- [ ] Pure SDK-free unit tests for DLSS-G capability gating, MFG multiplier clamping (`2x` RTX 40 / `2x-4x` RTX 50), Reflex handoff rules, and fail-open fallback.
- [ ] Full `Native Windows build` CI workflow.
- [ ] RTX 40/50 flat flight verifying `2x`/`3x`/`4x`, HUD HOLD/FOLLOW, latency/pacing, Alt+Enter / exclusive fullscreen recovery, and EDHM chaining.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
