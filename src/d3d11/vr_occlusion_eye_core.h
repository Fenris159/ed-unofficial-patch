#pragma once
// VR right-eye occlusion slot fix (Elite build 337337; fix.vr_right_eye_occlusion = on | off, default on in VR).
// Pure: build identity, byte pins, config parsing, right-eye tagging logic, slot/projection rules, x64 stub encoders,
// and log formatters, with no Windows headers so unit tests exercise every branch directly. vr_occlusion_eye_hook.cpp
// installs the hooks and patches and stands down on unknown builds or flat-only installs.
//
// WHAT HAPPENS IN STOCK BUILD 337337 (EliteDangerous64.exe; PE timestamp 1796740253, SizeOfImage 105758720):
//   In VR stereo, occ_update (exe+0x285FD00) already allocates, clears, and rasterizes Intel MaskedOcclusionCulling
//   buffers for BOTH eyes: slot 0 for MainView_Primary (left eye, viewMgr+0x90) and slot 1 for MainView_Secondary
//   (right eye, viewMgr+0x98), and the inspected BeginView/occ_update paths treat slots < 2 as perspective
//   main views. However, two query-side defects leave slot 1 unused on every VR frame:
//     1. mapViewMaskToOccSlot (exe+0x288A770) returns 0 for any main-view mask
//        with (edx & 3) != 0, with no return path for slot 1. Every right-eye culling query tests against the left eye's
//        occlusion buffer (slot 0), causing stereo-disparity false occlusion culls in the right eye.
//     2. All three occlusion test routines (TestMinMaxAABB exe+0x28D1E40, TestBox exe+0x28D2150, TestAABB exe+0x28D28A0)
//        branch on (slot == 0) instead of (slot < 2) when choosing perspective Proj8 (exe+0x28D9AD0) vs orthographic
//        Proj8_nonzero (exe+0x28D9E80). Querying slot 1 without fixing those three branches would project through the
//        orthographic shadow path.
//
// THE FIX:
//   1. After occ_update (exe+0x285FD00) runs in VR, verify that slot 1 is marked ready on the MOC backend
//      (backend + 0x160 == 1) and that MainView_Secondary's unique 64-bit viewBit ([rv + 0x8E0]) is present in
//      occSys's active-view bitmask ([occSys + 0x68]) and distinct from MainView_Primary's viewBit. Publish that
//      right-eye viewBit (or 0 whenever stereo/slot 1 is inactive).
//   2. After copyCullView (exe+0x28621B0) copies [viewDesc+0x558] -> [cullView+0x688] and [viewDesc+0x560] ->
//      [cullView+0x570], if [cullView+0x570] matches the live right-eye viewBit and [cullView+0x688] is a main view
//      ((flags & 0x3) != 0 && (flags & 0x7FF0) == 0), set tag bit 31 (0x80000000) on [cullView+0x688].
//   3. Patch mapViewMaskToOccSlot (exe+0x288A770) to return 1 when (edx & 0x3) != 0 && (edx & 0x80000000) != 0,
//      0 when (edx & 0x3) != 0 without bit 31, and fall through to exe+0x288A778 for all shadow/other masks.
//   4. Redirect the three `call Proj8_nonzero` rel32 operands (exe+0x28D1FA6, exe+0x28D23D1, exe+0x28D2A60) through
//      tiny stubs that dispatch slot == 1 to perspective Proj8 (exe+0x28D9AD0) and all slots >= 2 to Proj8_nonzero.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace edvr {
namespace vr_occ_eye {

// ---- identity: build 337337 -----------------------------------------------------------------------------------------------------
constexpr uint32_t kExpectedTimestamp = 1796740253u;
constexpr uint32_t kExpectedImageSize = 105758720u;

// Hook & patch RVAs on build 337337.
constexpr uint32_t kOccUpdateRva = 0x285FD00u;
constexpr uint32_t kCopyCullViewRva = 0x28621B0u;
constexpr uint32_t kCopyCullViewCopyBlockRva = 0x2862297u;
constexpr uint32_t kMapViewMaskToOccSlotRva = 0x288A770u;
constexpr uint32_t kTestMinMaxBranchRva = 0x28D1FA1u;
constexpr uint32_t kTestMinMaxCallRelRva = 0x28D1FA6u;
constexpr uint32_t kTestBoxBranchRva = 0x28D23CCu;
constexpr uint32_t kTestBoxCallRelRva = 0x28D23D1u;
constexpr uint32_t kTestAabbBranchRva = 0x28D2A5Bu;
constexpr uint32_t kTestAabbCallRelRva = 0x28D2A60u;
constexpr uint32_t kProj8Rva = 0x28D9AD0u;
constexpr uint32_t kProj8NonzeroRva = 0x28D9E80u;

// Verified struct offsets on build 337337 (from occ_update and the copyCullView field-copy block).
constexpr uintptr_t kRendererSceneOff = 0x1180u;
constexpr uintptr_t kSceneOccSysOff = 0xC8u;
constexpr uintptr_t kSceneViewMgrOff = 0x2CB8u;
constexpr uintptr_t kOccSysBackendOff = 0x60u;
constexpr uintptr_t kOccSysActiveMaskOff = 0x68u;
constexpr uintptr_t kBackendSlot0ReadyOff = 0xC0u;
constexpr uintptr_t kBackendSlotStride = 0xA0u;
constexpr uintptr_t kBackendSlot1ReadyOff = kBackendSlot0ReadyOff + kBackendSlotStride;   // 0x160
constexpr uintptr_t kViewMgrLeftWrapOff = 0x90u;
constexpr uintptr_t kViewMgrRightWrapOff = 0x98u;
constexpr uintptr_t kWrapRenderViewOff = 0x48u;
constexpr uintptr_t kRenderViewBitOff = 0x8E0u;
constexpr uintptr_t kCullViewBitOff = 0x570u;
constexpr uintptr_t kCullViewTypeFlagsOff = 0x688u;

// View-type bit masks on [cullView + 0x688]. The inspected 337337 readers use lower bits;
// alias-complete safety of reserving bit 31 is still unverified (docs/vr-occlusion-right-eye.md).
constexpr uint32_t kMainViewFlagsMask = 0x00000003u;
constexpr uint32_t kShadowViewFlagsMask = 0x00007FF0u;
constexpr uint32_t kRightEyeTagBit = 0x80000000u;

// Verified byte pins on build 337337.
constexpr uint8_t kOccUpdateHead[16] = {
    0x48, 0x89, 0x5C, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20, 0x55, 0x57, 0x41, 0x54, 0x41, 0x56,
};
constexpr uint8_t kCopyCullViewHead[16] = {
    0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C, 0x24, 0x10, 0x48, 0x89, 0x74, 0x24, 0x18, 0x57,
};
constexpr uint8_t kCopyCullViewBlock[26] = {
    0x8B, 0x86, 0x58, 0x05, 0x00, 0x00, 0x89, 0x83, 0x88, 0x06, 0x00, 0x00, 0x48,
    0x8B, 0x86, 0x60, 0x05, 0x00, 0x00, 0x48, 0x89, 0x83, 0x70, 0x05, 0x00, 0x00,
};
constexpr uint8_t kMapSlotHead[16] = {
    0xF6, 0xC2, 0x03, 0x74, 0x03, 0x33, 0xC0, 0xC3, 0xF6, 0xC2, 0x10, 0x74, 0x06, 0xB8, 0x02, 0x00,
};
constexpr uint8_t kTestMinMaxBranch[16] = {
    0x85, 0xDB, 0x74, 0x07, 0xE8, 0xD6, 0x7E, 0x00, 0x00, 0xEB, 0x05, 0xE8, 0x1F, 0x7B, 0x00, 0x00,
};
constexpr uint8_t kTestBoxBranch[16] = {
    0x85, 0xDB, 0x74, 0x07, 0xE8, 0xAB, 0x7A, 0x00, 0x00, 0xEB, 0x05, 0xE8, 0xF4, 0x76, 0x00, 0x00,
};
constexpr uint8_t kTestAabbBranch[16] = {
    0x85, 0xFF, 0x74, 0x07, 0xE8, 0x1C, 0x74, 0x00, 0x00, 0xEB, 0x05, 0xE8, 0x65, 0x70, 0x00, 0x00,
};
constexpr uint8_t kProj8Head[10] = {
    0x48, 0x8B, 0xC4, 0x48, 0x81, 0xEC, 0xD8, 0x00, 0x00, 0x00,
};
constexpr uint8_t kProj8NonzeroHead[10] = {
    0x48, 0x8B, 0xC4, 0x48, 0x81, 0xEC, 0xD8, 0x00, 0x00, 0x00,
};

inline uint16_t load16(const uint8_t* p) noexcept { uint16_t v; std::memcpy(&v, p, 2); return v; }
inline uint32_t load32(const uint8_t* p) noexcept { uint32_t v; std::memcpy(&v, p, 4); return v; }
inline int32_t load32s(const uint8_t* p) noexcept { int32_t v; std::memcpy(&v, p, 4); return v; }

struct Image {
    const uint8_t* base = nullptr;
    size_t size = 0;
    bool has(uint64_t rva, size_t n) const noexcept { return base && rva <= size && n <= size - rva; }
    const uint8_t* at(uint64_t rva) const noexcept { return base + rva; }
};

struct Located {
    uint32_t stamp = 0;
    uint32_t sizeOfImage = 0;
    char how[320] = {};
    char why[320] = {};
};

inline bool pinMatches(const Image& img, uint32_t rva, const uint8_t* expected, size_t len) noexcept {
    return img.has(rva, len) && std::memcmp(img.at(rva), expected, len) == 0;
}

inline bool locate(const uint8_t* base, size_t knownSize, Located* out) noexcept {
    *out = Located{};
    if (!base) {
        std::snprintf(out->why, sizeof(out->why), "the game's module could not be resolved");
        return false;
    }
    const size_t minHdr = 0x400;
    if (knownSize && knownSize < minHdr) {
        std::snprintf(out->why, sizeof(out->why), "the module header is truncated");
        return false;
    }
    const uint32_t peOff = load32(base + 0x3C);
    if (peOff < 0x40u || peOff > 0x300u) {
        std::snprintf(out->why, sizeof(out->why), "the PE header offset is implausible");
        return false;
    }
    if (std::memcmp(base + peOff, "PE\0\0", 4) != 0 || load16(base + peOff + 24) != 0x20Bu) {
        std::snprintf(out->why, sizeof(out->why), "the module is not a PE32+ image");
        return false;
    }
    out->stamp = load32(base + peOff + 8);
    out->sizeOfImage = load32(base + peOff + 0x50);
    if (out->stamp != kExpectedTimestamp || out->sizeOfImage != kExpectedImageSize) {
        std::snprintf(out->why, sizeof(out->why),
                      "PE stamp %u and image size %u are not build 337337's (%u / %u); standing down",
                      out->stamp, out->sizeOfImage, kExpectedTimestamp, kExpectedImageSize);
        return false;
    }
    Image img;
    img.base = base;
    img.size = knownSize ? knownSize : out->sizeOfImage;
    if (!pinMatches(img, kOccUpdateRva, kOccUpdateHead, sizeof(kOccUpdateHead))) {
        std::snprintf(out->why, sizeof(out->why), "prologue mismatch at occ_update exe+0x%X", kOccUpdateRva);
        return false;
    }
    if (!pinMatches(img, kCopyCullViewRva, kCopyCullViewHead, sizeof(kCopyCullViewHead))) {
        std::snprintf(out->why, sizeof(out->why), "prologue mismatch at copyCullView exe+0x%X", kCopyCullViewRva);
        return false;
    }
    if (!pinMatches(img, kCopyCullViewCopyBlockRva, kCopyCullViewBlock, sizeof(kCopyCullViewBlock))) {
        std::snprintf(out->why, sizeof(out->why), "field-copy mismatch at copyCullView exe+0x%X", kCopyCullViewCopyBlockRva);
        return false;
    }
    if (!pinMatches(img, kMapViewMaskToOccSlotRva, kMapSlotHead, sizeof(kMapSlotHead))) {
        std::snprintf(out->why, sizeof(out->why), "entry mismatch at mapViewMaskToOccSlot exe+0x%X", kMapViewMaskToOccSlotRva);
        return false;
    }
    if (!pinMatches(img, kTestMinMaxBranchRva, kTestMinMaxBranch, sizeof(kTestMinMaxBranch))) {
        std::snprintf(out->why, sizeof(out->why), "slot-branch mismatch at TestMinMaxAABB exe+0x%X", kTestMinMaxBranchRva);
        return false;
    }
    if (!pinMatches(img, kTestBoxBranchRva, kTestBoxBranch, sizeof(kTestBoxBranch))) {
        std::snprintf(out->why, sizeof(out->why), "slot-branch mismatch at TestBox exe+0x%X", kTestBoxBranchRva);
        return false;
    }
    if (!pinMatches(img, kTestAabbBranchRva, kTestAabbBranch, sizeof(kTestAabbBranch))) {
        std::snprintf(out->why, sizeof(out->why), "slot-branch mismatch at TestAABB exe+0x%X", kTestAabbBranchRva);
        return false;
    }
    if (!pinMatches(img, kProj8Rva, kProj8Head, sizeof(kProj8Head))) {
        std::snprintf(out->why, sizeof(out->why), "prologue mismatch at Proj8 exe+0x%X", kProj8Rva);
        return false;
    }
    if (!pinMatches(img, kProj8NonzeroRva, kProj8NonzeroHead, sizeof(kProj8NonzeroHead))) {
        std::snprintf(out->why, sizeof(out->why), "prologue mismatch at Proj8_nonzero exe+0x%X", kProj8NonzeroRva);
        return false;
    }
    std::snprintf(out->how, sizeof(out->how),
                  "build 337337 (PE stamp %u, image size %u); all 9 occlusion-slot pins verified",
                  out->stamp, out->sizeOfImage);
    return true;
}

// ---- pure stereo right-eye selection, slot resolution, and projection rules -----------------------------------------------------

// Parses fix.vr_right_eye_occlusion (default on; "off", "0", or "false" disables routing).
inline bool parseEnabled(const char* value) noexcept {
    if (!value || !*value) return true;
    return std::strcmp(value, "off") != 0 && std::strcmp(value, "0") != 0 && std::strcmp(value, "false") != 0;
}

// Returns the right-eye viewBit to tag on this frame, or 0 whenever stereo slot 1 is not live.
inline uint64_t selectLiveRightEyeBit(bool vrActive, uint8_t slot1Ready, uint64_t occActiveMask,
                                      uint64_t leftBit, uint64_t rightBit) noexcept {
    if (!vrActive || slot1Ready != 1u || rightBit == 0u || rightBit == leftBit) return 0u;
    if ((occActiveMask & rightBit) == 0u) return 0u;
    return rightBit;
}

// True iff copyCullView should mark [cullView + 0x688] with kRightEyeTagBit.
inline bool shouldTagRightEye(bool vrActive, uint64_t liveRightEyeBit, uint64_t cullViewBit, uint32_t viewTypeFlags) noexcept {
    if (!vrActive || liveRightEyeBit == 0u || cullViewBit != liveRightEyeBit) return false;
    if ((viewTypeFlags & kMainViewFlagsMask) == 0u) return false;
    if ((viewTypeFlags & kShadowViewFlagsMask) != 0u) return false;
    return true;
}

inline uint32_t tagRightEyeFlags(uint32_t viewTypeFlags) noexcept {
    return viewTypeFlags | kRightEyeTagBit;
}

// Mirrors patched mapViewMaskToOccSlot (exe+0x288A770):
// main views with kRightEyeTagBit map to slot 1 (right eye); untagged main views map to slot 0 (left/flat);
// shadow masks map to slots 2..9.
inline uint32_t resolveOccSlot(uint32_t viewTypeFlags) noexcept {
    if ((viewTypeFlags & kMainViewFlagsMask) != 0u) {
        return (viewTypeFlags & kRightEyeTagBit) != 0u ? 1u : 0u;
    }
    for (uint32_t i = 0; i < 8u; ++i) {
        if ((viewTypeFlags & (0x10u << i)) != 0u) return 2u + i;
    }
    return 0xFFFFFFFFu;
}

// Mirrors patched Proj8 (perspective) vs Proj8_nonzero (orthographic) dispatch in TestMinMaxAABB/TestBox/TestAABB:
// both perspective main-view slots (0 = left/flat, 1 = right VR) use Proj8; shadow slots (>= 2) use Proj8_nonzero.
inline bool isPerspectiveSlot(uint32_t slot) noexcept {
    return slot < 2u;
}

// ---- x64 stub encoders ----------------------------------------------------------------------------------------------------------
constexpr size_t kMapSlotStubBytes = 31u;
constexpr size_t kProjDispatchStubBytes = 40u;

// Encodes the mapViewMaskToOccSlot entry stub (31 bytes):
//   test dl, 3; je .shadows; xor eax, eax; test edx, 0x80000000; setne al; ret; .shadows: jmp [rip+0] -> fallthroughAddr
inline size_t encodeMapSlotStub(uint8_t* out, size_t cap, uintptr_t fallthroughAddr) noexcept {
    if (!out || cap < kMapSlotStubBytes) return 0u;
    const uint8_t code[kMapSlotStubBytes] = {
        0xF6, 0xC2, 0x03,                         // test dl, 3
        0x74, 0x0C,                               // je +0x0C -> 0x11 (.shadows)
        0x33, 0xC0,                               // xor eax, eax
        0xF7, 0xC2, 0x00, 0x00, 0x00, 0x80,       // test edx, 0x80000000
        0x0F, 0x95, 0xC0,                         // setne al
        0xC3,                                     // ret
        0xFF, 0x25, 0x00, 0x00, 0x00, 0x00,       // jmp qword ptr [rip+0]
        0, 0, 0, 0, 0, 0, 0, 0,                   // fallthroughAddr (exe+0x288A778)
    };
    std::memcpy(out, code, sizeof(code));
    std::memcpy(out + 23, &fallthroughAddr, 8);
    return kMapSlotStubBytes;
}

enum class SlotReg : uint8_t { Ebx = 0xFBu, Edi = 0xFFu };

// Encodes a Proj8_nonzero call-site dispatch stub (40 bytes):
//   cmp <ebx|edi>, 1; je .persp; jmp [rip+0] -> proj8NonzeroAddr;
//   .persp: mov byte ptr [rip+seenDisp32], 1; jmp [rip+0] -> proj8Addr.
// Preserves every register (including rcx, rdx, r8, r9, xmm*, rsp, and nonvolatiles).
inline size_t encodeProjDispatchStub(uint8_t* out, size_t cap, SlotReg reg, uintptr_t stubRuntimeAddr,
                                     uintptr_t seenFlagAddr, uintptr_t proj8Addr, uintptr_t proj8NonzeroAddr) noexcept {
    if (!out || cap < kProjDispatchStubBytes) return 0u;
    const intptr_t disp = static_cast<intptr_t>(seenFlagAddr) - static_cast<intptr_t>(stubRuntimeAddr + 0x1Au);
    if (disp < INT32_MIN || disp > INT32_MAX) return 0u;
    const int32_t disp32 = static_cast<int32_t>(disp);
    uint8_t code[kProjDispatchStubBytes] = {
        0x83, static_cast<uint8_t>(reg), 0x01,    // cmp <ebx|edi>, 1
        0x74, 0x0E,                               // je +0x0E -> 0x13 (.persp)
        0xFF, 0x25, 0x00, 0x00, 0x00, 0x00,       // jmp qword ptr [rip+0]
        0, 0, 0, 0, 0, 0, 0, 0,                   // proj8NonzeroAddr
        0xC6, 0x05, 0, 0, 0, 0, 0x01,             // mov byte ptr [rip+disp32], 1
        0xFF, 0x25, 0x00, 0x00, 0x00, 0x00,       // jmp qword ptr [rip+0]
        0, 0, 0, 0, 0, 0, 0, 0,                   // proj8Addr
    };
    std::memcpy(code + 11, &proj8NonzeroAddr, 8);
    std::memcpy(code + 21, &disp32, 4);
    std::memcpy(code + 32, &proj8Addr, 8);
    std::memcpy(out, code, sizeof(code));
    return kProjDispatchStubBytes;
}

// ---- telemetry & log formats ----------------------------------------------------------------------------------------------------
constexpr uint64_t kHeartbeatMs = 600000ull;   // 10 minutes (matches terrain_cull_cover)

inline int formatLive(char* out, size_t cap, const char* how, bool enabled) noexcept {
    return std::snprintf(out, cap,
                         "vr occlusion eye: installed (%s); fix.vr_right_eye_occlusion = %s (%s)",
                         how ? how : "", enabled ? "on" : "off",
                         enabled ? "routing MainView_Secondary to MOC slot 1 with perspective Proj8"
                                 : "paused; using stock left-eye occlusion queries");
}

inline int formatSettingChange(char* out, size_t cap, bool enabled) noexcept {
    return std::snprintf(out, cap,
                         "vr occlusion eye: fix.vr_right_eye_occlusion = %s (%s)",
                         enabled ? "on" : "off",
                         enabled ? "routing MainView_Secondary to MOC slot 1 with perspective Proj8"
                                 : "paused; using stock left-eye occlusion queries");
}

inline int formatInert(char* out, size_t cap, const char* why) noexcept {
    return std::snprintf(out, cap, "vr occlusion eye: stood down (%s)", why ? why : "");
}

inline int formatFirstRouted(char* out, size_t cap, uint64_t rightEyeBit) noexcept {
    return std::snprintf(out, cap,
                         "vr occlusion eye: first VR stereo frame routed right eye (viewBit 0x%llX) to MOC slot 1",
                         static_cast<unsigned long long>(rightEyeBit));
}

inline int formatHeartbeat(char* out, size_t cap, uint64_t occFrames, uint64_t rightTagged,
                           bool seenMinMax, bool seenBox, bool seenAabb) noexcept {
    return std::snprintf(out, cap,
                         "vr occlusion eye: 10m heartbeat - stereo frames=%llu, right-eye cull views tagged=%llu, "
                         "slot-1 perspective Proj8 reached (MinMax=%u, Box=%u, AABB=%u)",
                         static_cast<unsigned long long>(occFrames), static_cast<unsigned long long>(rightTagged),
                         seenMinMax ? 1u : 0u, seenBox ? 1u : 0u, seenAabb ? 1u : 0u);
}

}  // namespace vr_occ_eye
}  // namespace edvr
