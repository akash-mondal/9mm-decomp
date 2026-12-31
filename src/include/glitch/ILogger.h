#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/IReferenceCounted.h"
#include <cstdarg>

namespace glitch {
// size about 0x8 (never allocated alone)
struct ILogger : glitch::IReferenceCounted {
    virtual glitch::ELOG_LEVEL getLogLevel() const = 0; // slot +0x0C
    virtual void setLogLevel(glitch::ELOG_LEVEL) = 0; // slot +0x10
    virtual void log(const char *, glitch::ELOG_LEVEL) = 0; // slot +0x14
    virtual void log(const char *, const char *, glitch::ELOG_LEVEL) = 0; // slot +0x18
    virtual void log(const wchar_t *, const char *, glitch::ELOG_LEVEL) = 0; // slot +0x1C
    virtual void log(const wchar_t *, const wchar_t *, glitch::ELOG_LEVEL) = 0; // slot +0x20
    virtual void logf(glitch::ELOG_LEVEL, const char *, va_list) = 0; // slot +0x24
};
}
SIZE_IS(glitch::ILogger, 0x8); // estimated
