# PR 1 (#360): feat(dlss): add Preset E (CNN Fast) option and NGX DRS preset override detection

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `feat/dlss/preset-e-and-drs-override` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Re-expose NVIDIA DLSS Preset `E` (CNN Fast, preset `5`) on `fix.temporal_aa_model` for mid-range RTX cards at ultrawide/4K, and register an NGX logging callback to detect and log silent NVIDIA App / DRS global preset overrides.

## DX11 -> DX12 Transfer Contract

~90% transfers directly to Cobra DX12 (preset logic, config/menu, and NGX override log parser are API-agnostic; only NGX create/eval calls swap D3D11 -> D3D12).

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | **#360 (this PR)** | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | #361 | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | #363 | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 5 | #364 | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | #365 | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- `src/d3d11/dlaa.h` / `src/d3d11/dlaa.cpp` (`dlaaSafe()`, `applyPresetHints()`, `presetFor()`, NGX `LoggingInfo` callback)
- `src/d3d11/menu.cpp` and `edup.ini` (`fix.temporal_aa_model` choices)
- `tools/dlaa_mode_test/` (pure SDK-free unit tests for preset mapping and DRS log line parsing)

## Config / Policy Gate (`CONTRIBUTING.md`)

- Confirm re-adding `e` to `fix.temporal_aa_model` (currently `k | l | m`; `j` and `auto` were removed 2026-10-21) in a tracking issue before marking ready (`CONTRIBUTING.md`).
- CODEOWNERS impact: **No**

## Explicit Non-Goals

- Do not change `pInBiasCurrentColorMask` in `flat_mono_resolve.cpp` (separate adjacent fix).
- Do not change flat render scaling (handled in PR 2).

## Validation & Flight Checklist

- [ ] Red-before-green unit tests in `tools/dlaa_mode_test/` covering Preset `E` pass-through in `dlaaSafe()`/`presetFor()` and NGX DRS override log line parsing.
- [ ] Full `Native Windows build` CI workflow (`.github/workflows/release.yml`).
- [ ] Flat DLSS flight comparing Preset `E` vs `K` `backend` GPU time and verifying DRS override detection.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
