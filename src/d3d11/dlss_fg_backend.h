#pragma once

#include <cstdint>
#include <memory>

#include "dlss_fg_timing.h"

namespace edvr {

class IFgBackend;

// Supplied by the owner that can correlate one flat simulation iteration with
// the render outputs for a host frame. Matrices are unjittered, row-major.
struct DlssFgFrame {
    uint32_t engineFrame = 0;
    float viewToClip[4][4]{};
    float clipToView[4][4]{};
    float clipToPreviousClip[4][4]{};
    float previousClipToClip[4][4]{};
    float position[3]{}, up[3]{}, right[3]{}, forward[3]{};
    float nearPlane = 0.f, farPlane = 0.f, fovRadians = 0.f, aspect = 0.f;
    bool depthInverted = false;
    bool motionDilated = false;
    bool motionJittered = false;
    bool cameraValid = false;
};

// A lease spans SDK initialization through shutdown. The engine owner must
// admit only the flat profile and exclude any native VR Reflex/PCL owner.
// Suspend and drain callbacks on Detach before allowing SDK shutdown. Keep
// ownership if Release reports that the SDK could not be stopped.
class IDlssFgFrameSource {
public:
    using Emit = bool (*)(void*, uint32_t, DlssFgPhase) noexcept;
    virtual ~IDlssFgFrameSource() = default;
    virtual bool AcquireFlatTiming() noexcept = 0;
    virtual bool Attach(void*, Emit, uint32_t pingMessage) noexcept = 0;
    virtual void Detach() noexcept = 0;
    virtual void Release(bool runtimeStopped) noexcept = 0;
    virtual bool Frame(uint32_t hostFrame, DlssFgFrame&) noexcept = 0;
};

std::unique_ptr<IFgBackend> makeDlssFgBackend(IDlssFgFrameSource* source);
const char* dlssFgUnavailableReason(const IDlssFgFrameSource* source);
bool dlssFgBackendFailed(const IFgBackend&);
void dlssFgBackendPause(IFgBackend&);

}  // namespace edvr
