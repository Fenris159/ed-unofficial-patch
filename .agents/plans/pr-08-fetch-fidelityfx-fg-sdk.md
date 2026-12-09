# PR 8 (#367): chore(fsr4): extend FidelityFX SDK v2.4.0 fetcher for DX12 Frame Generation

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `chore/fsr4/fetch-fidelityfx-fg-sdk` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Extend `tools/fetch_fsr4.py` (already pinned to FidelityFX-SDK v2.4.0 commit `7539ae8b`) to fetch, SHA-256-verify, and stage the FidelityFX Frame Generation DX12 headers and signed runtime (`amd_fidelityfx_framegeneration_dx12.dll`), and update the stale D8 docstring comment to reflect the 2026-11-21 reversal.

## DX11 -> DX12 Transfer Contract

100% transfers directly to Cobra DX12: `amd_fidelityfx_framegeneration_dx12.dll` is already DX12-native and shares `amd_fidelityfx_loader_dx12.dll`.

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
| PR 8 | **#367 (this PR)** | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- `tools/fetch_fsr4.py` (add FG headers + `amd_fidelityfx_framegeneration_dx12.dll` SHA-256 pins; refresh stale D8 docstring)
- `build.bat`, `.github/workflows/release.yml`, `tools/package_native.py` (add `fsr_fg` row to `FILES` under group `fsr4`), `docs/building.md`

## Config / Policy Gate (`CONTRIBUTING.md`)

- CODEOWNERS review required (`tools/package_native.py`, `.github/workflows/release.yml`). Note D8 was reversed 2026-11-21 in `docs/fsr-upscaler-design-2026-09-16.md`.
- CODEOWNERS impact: **Yes (`.github/workflows/release.yml`, `tools/package_native.py`)**

## Explicit Non-Goals

- No C++ FSR-FG backend code here (that is PR 9).
- Do not alter FSR 4 upscaler version pinning (`4.1.2`).

## Validation & Flight Checklist

- [ ] `python3 tools/fetch_fsr4.py --self-test` and `--dry-run` (verifying zero writes).
- [ ] `python3 tools/package_native.py --self-test` and `python3 tools/check_tool_conventions.py`.
- [ ] Full `Native Windows build` CI workflow.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
