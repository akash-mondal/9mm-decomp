#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace os {
// size not seen
struct Printer {
    static void log(const char *, glitch::ELOG_LEVEL); // 0x333172
    static void log(const char *, const char *, glitch::ELOG_LEVEL); // 0x33319a
    static void setLogLevel(glitch::ELOG_LEVEL); // 0x3331ca
    static glitch::ELOG_LEVEL getLogLevel(); // 0x3331ec
    static void logf(glitch::ELOG_LEVEL, const char *, ...); // 0x333302

    static glitch::CLogger *Logger; // 0x51cc18
};
}}
