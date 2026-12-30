#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch {
// size about 0x10 (never allocated alone)
struct CLogger : glitch::IReferenceCounted {
    void setReceiver(glitch::IEventReceiver *); // 0x2b2d50

    int m_logLevel; // +0x8
    glitch::IEventReceiver *m_receiver; // +0xC
};
}
SIZE_IS(glitch::CLogger, 0x10); // estimated
AT(glitch::CLogger, m_receiver, 0xC);
