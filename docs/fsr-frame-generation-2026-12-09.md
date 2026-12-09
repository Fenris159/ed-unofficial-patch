# FidelityFX DX12 frame generation

## Status

Implemented for the flat DX12 presenter; native validation and game flights
are required before review readiness. No AMD, Intel, or NVIDIA hardware
flight has been performed for this implementation. DLSS-G remains blocked
by its separate engine timing contract.

The backend asks AMD's pinned runtime for providers on the actual device,
creates one of those contexts, and confirms the selected provider. Adapter
vendor names do not establish support. The common frame-generation API
produces one intermediate image: 2x total. Higher requested multipliers
remain limited to that mode.

## Inputs and composition

The existing flat resolver supplies current motion, reversed-infinite depth,
unjittered camera rows, jitter, frame time and reset. Physical metadata comes
from the same six camera rows, including their separate world position.
Invalid, skewed, non-finite or off-centre camera data refuses interpolation.

FSR uses AMD's **HUDLessColor extraction** mode. The displayed color retains
the HUD and menus. The existing cockpit HOLD/FOLLOW decision determines the
current HUD-less picture; on foot, the existing HUD capture remains in use.
The backend requires fresh HUD-less and UI inputs, but does not register a
second UI texture over an already composed picture. Dedicated UiTexture
composition is a different SDK alternative and is not implemented here.
[Pinned AMD composition contract](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/docs/techniques/frame-interpolation-api.md#ui-composition)

## Ordering and lifetime

A backend-owned command list runs preparation on the presenter's direct
queue, after the feeder submission. Every enabled frame follows Configure,
PrepareV2, then the SDK generation callback. Interpolation uses the direct
queue; presentation and composition belong to AMD's swap chain. SDK presents
and the direct queue drain before the feeder's single shared resource set
can be reused. This conservative synchronization needs performance flights.
[Pinned AMD call order](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/docs/techniques/frame-interpolation-ml.md#call-order),
[resource lifetime](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/docs/techniques/frame-interpolation-api.md#resource-lifetime)

SR and FG share one process-pinned loader and provider-list reader, while
retaining independent contexts and provider selection. Resize disables and
drains generation before rebuilding its context. Shutdown detaches callbacks,
drains, destroys the FG context, destroys the swap-chain context, then releases
the proxy. Waits run outside the callback mutex. A failed drain retains SDK
state and input references until process exit rather than freeing GPU work
in flight. Actual presentation counts use the host's DXGI statistics; the
requested multiplier is never reported as a measured count.
[Pinned AMD shutdown contract](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/docs/techniques/frame-interpolation-api.md#shutdown)

Missing SDK/runtime/provider, refused contexts, rejected inputs and runtime
errors select rendered presentation or the feeder's plain fallback. Device
loss and failed GPU drains still need hardware failure testing. The native
host rig uses a fake AMD API DLL and software WARP for boundary receipts;
it does not emulate interpolation quality, pacing or hardware compatibility.
