#pragma once

#include "config.h"
#include "frame_generation_policy.h"

namespace edvr {

inline FgRequest configuredFrameGeneration(const Config& config) {
    return readFrameGeneration(
        [&config](const char* key, const char* def) { return config.getString(key, def); },
        [&config](const char* key, bool def) { return config.getBool(key, def); },
        [&config](const char* key, int def, int lo, int hi) { return config.getIntInRange(key, def, lo, hi); });
}

}  // namespace edvr
