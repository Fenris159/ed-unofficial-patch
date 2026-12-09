# PR 4 (#363): refactor(dx12): extract shared DX12 frame-generation host and thin D3D11 feeder

> **Implementation draft.** The flat XeSS-SR producer and its launch gate remain in use. The DX12 host and D3D11 feeder run through the existing Present and resolve hooks.

## Scope & Goal

Behavior-preserving refactor extracting D3D11<->D3D12 interop primitives and the flat swap-chain presenter host out of `xess_engine.cpp` and `xess_fg.cpp` into a two-layer DX12-ready architecture: (1) pure-DX12 `IFgBackend`/`FgHost` interface and (2) thin D3D11->D3D12 feeder that deletes cleanly once Cobra moves to DX12.

## DX11 -> DX12 Transfer Contract

Core DX12 enabler: Layer 1 (`fg_host.h`/`fg_backend.h`, pure `ID3D12*` resources + `#341` HUD-less/UI-texture + HOLD/FOLLOW policy) transfers 100%; Layer 2 (`fg_d3d11_feeder`) deletes cleanly on Cobra DX12.

## Stack & Cross-Links

| Slot | PR | Branch | Base | Prerequisites | Status |
|---|---|---|---|---|---|
| PR 1 | #360 | `feat/dlss/preset-e-and-drs-override` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 2 | #361 | `feat/upscaler/flat-exact-render-scales` | `development` | None (independent) | Draft scaffold (code-empty) |
| PR 3 | #362 | `perf/dx11/215-flat-dlss-fast-gate` | `development` | None (independent; refs #215; requires 60s `flat_cpu_timing = on` capture first) | Draft scaffold (code-empty) |
| PR 4 | **#363 (this PR)** | `refactor/dx12/shared-fg-host-bridge` | `development` | None (independent; **foundation branch for PR 5 (#364), PR 7 (#366), PR 9 (#368)**) | Implementation draft |
| PR 5 | #364 | `feat/xess/decouple-fg-from-xess-sr` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)** (`refactor/dx12/shared-fg-host-bridge`) | Draft scaffold (code-empty) |
| PR 6 | #365 | `chore/dlss/fetch-streamline-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 7 (#366)**) | Draft scaffold (code-empty) |
| PR 7 | #366 | `feat/dlss/streamline-dlss-g-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 6 (#365)** (`chore/dlss/fetch-streamline-sdk`); coordinates with upstream `#271` (NVIDIA Reflex) | Draft scaffold (code-empty) |
| PR 8 | #367 | `chore/fsr4/fetch-fidelityfx-fg-sdk` | `development` | None (independent; CODEOWNERS; **SDK prereq for PR 9 (#368)**) | Draft scaffold (code-empty) |
| PR 9 | #368 | `feat/fsr4/fidelityfx-frame-gen` | `refactor/dx12/shared-fg-host-bridge` | Stacked on **PR 4 (#363)**; requires **PR 8 (#367)** (`chore/fsr4/fetch-fidelityfx-fg-sdk`) | Draft scaffold (code-empty) |

## Existing Owners to Reuse (`CODING_STANDARDS.md`: One Owner)

- `d3d11_dx12_bridge` owns adapter-matched device creation, NT texture and fence sharing, and keyed-mutex acquisition. XeSS-SR and the feeder use the same primitives. The SR adapter lends its existing queue with retained references.
- `fg_host` owns the proxy and DXGI factory, frame IDs, input submission state, HOLD/FOLLOW policy, and the presented-frame tally. `xess_fg.cpp` owns the Intel runtime and implements `IFgBackend`. `fg_d3d11_feeder` owns the hidden and plain swap chains, D3D11 copies, shared surfaces, and the transfer command ring and fences.
- `src/d3d11/xess_fg_hud_motion.h` & `src/d3d11/xess_fg_presented.h` (generalize pure HOLD/FOLLOW and presented-rate helpers for any FG backend)
- `src/d3d11/device_hook.cpp`, `src/d3d11/flat_runtime.cpp`, `src/d3d11/flat_mono_resolve.cpp` (route through shared `FgHost` entry points, preserving `#341` `FlatComputeInternalScope` guards)

## Config / Policy Gate (`CONTRIBUTING.md`)

- None -- strictly behavior-preserving refactor with zero config or menu changes.
- CODEOWNERS impact: **No**

## Explicit Non-Goals

- Do not enable XeSS-FG on DLSS/FSR/TAA yet (that is PR 5).
- Do not change any `.ini` keys, menu labels, or user-visible behavior.

## Validation & Flight Checklist

- [ ] All existing FG/bridge rigs (`tools/xess_fg_hud_motion_test`, `tools/native_perf_history_test`, `tools/desktop_window_test`, `tools/flat_sharpen_test`) stay green.
- [ ] New pure unit tests for `IFgBackend` lifecycle, fault fallback, and monotonic fence/slot state.
- [ ] Full `Native Windows build` CI workflow + flat XeSS-SR + XeSS-FG sanity flight confirming zero regression from `#341`/`#351`.
- [ ] Light gates: `python3 tools/check_status_blocks.py --self-test && python3 tools/check_status_blocks.py && python3 tools/check_agent_material.py --self-test && python3 tools/check_agent_material.py`
- [ ] Report every check run, exact commit SHA, and every skipped check with its reason.
