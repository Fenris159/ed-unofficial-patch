# PR 9 (#368): feat(fsr4): add AMD FidelityFX DX12 frame generation backend on shared DX12 host

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) via `refactor/dx12/shared-fg-host-bridge` and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `feat/fsr4/fidelityfx-frame-gen` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Implement AMD FidelityFX Frame Generation DX12 (`2x`, cross-vendor across AMD, Intel, and NVIDIA RTX 20/30/40/50) as an `IFgBackend` on the pure-DX12 Layer 1 host from PR 4, sharing `amd_fidelityfx_loader_dx12.dll` cleanly with `fsr4_engine.cpp`.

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
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | **#368 (this PR)** | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- New `src/d3d11/fsr_fg_backend.h/.cpp` implementing `IFgBackend` via `ffx-api` DX12 Frame Generation + HUD-less/UI composition callbacks
- `src/d3d11/fsr4_engine.cpp` (verify safe coexistence when `fix.temporal_aa = fsr4` and FSR-FG both use `amd_fidelityfx_loader_dx12.dll` on the shared D3D12 device)
- `src/d3d11/menu.cpp`, `src/common/flat_profile_keys.h`, `edup.ini`, `src/installer/plan.cpp`

## Config / Policy Gate (`CONTRIBUTING.md`)

- Align with the multi-backend FG config key agreed for PR 7 (`CONTRIBUTING.md`).
- CODEOWNERS impact: **Only if `tools/package_native.py` changes**

## Explicit Non-Goals

- Do not modify FSR 3 (D3D11) or FSR 4 upscaler math.
- Do not touch VR routes (flat-profile DX12 swap-chain presenter only).

## Validation & Flight Checklist

- [ ] Pure SDK-free unit tests for FSR-FG capability gating, coexistence with `fsr4`, and fail-open fallback.
- [ ] Full `Native Windows build` CI workflow.
- [ ] Flat Borderless flights on AMD (FSR 3/4 + FSR-FG) and NVIDIA (DLSS + FSR-FG, including RTX 20/30) verifying `2x` pacing, HUD HOLD/FOLLOW, and clean fallback.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
