# PR 6 (#365): chore(dlss): add pinned NVIDIA Streamline SDK fetcher and build/CI wiring

> **Draft scaffold (code-empty):** This branch starts from `upstream/development` (`951bb20d`) and currently contains only this agent working plan (zero production code changes). Collaborators and agents can commit directly on `chore/dlss/fetch-streamline-sdk` and remove or finalize this file before marking the PR ready for review (`.agents/**` is `export-ignore`).

## Scope & Goal

Add `tools/fetch_streamline.py` (pinned release, per-file SHA-256 verification, `--dry-run`, `--verify`, `--self-test`) and wire optional `EDUP_STREAMLINE_SDK` / `EDVR_HAVE_STREAMLINE` discovery into `build.bat`, `tools/sdk_paths.py`, and CI.

## DX11 -> DX12 Transfer Contract

100% transfers directly to Cobra DX12: NVIDIA Streamline (`sl.interposer`, `sl.common`, `sl.dlss_g`, `sl.pcl`) is already DX12-native.

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | #360 | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | #361 | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | #363 | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 5 | #364 | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | **#365 (this PR)** | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- New `tools/fetch_streamline.py` (following `tools/fetch_ngx.py` and `tools/fetch_xess.py` conventions)
- `tools/sdk_paths.py`, `build.bat`, `.github/workflows/release.yml`, `docs/building.md`
- `tools/package_native.py` (only if license review approves release bundling; document NVIDIA license terms clearly)

## Config / Policy Gate (`CONTRIBUTING.md`)

- Confirm NVIDIA Streamline redistribution license terms with `@characterecho-sean` before bundling DLLs in release packages (CODEOWNERS review required).
- CODEOWNERS impact: **Yes (`.github/workflows/release.yml`, `tools/package_native.py`)**

## Explicit Non-Goals

- No C++ DLSS-G runtime code here (that is PR 7).
- Do not duplicate `#271`'s `tools/fetch_reflex.py` NVAPI/Reflex subset.

## Validation & Flight Checklist

- [ ] `python3 tools/fetch_streamline.py --self-test` and `--dry-run` (verifying zero writes).
- [ ] `python3 tools/check_tool_conventions.py` and `python3 tools/check_agent_material.py`.
- [ ] Full `Native Windows build` CI workflow (both with and without `EDUP_STREAMLINE_SDK`).
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
