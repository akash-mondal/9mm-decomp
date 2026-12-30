#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch {
// size 0x8
struct CTimer : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~CTimer(); // slot +0x00 0x31bebc
    HEADER_INLINE virtual unsigned int getRealTime() const; // slot +0x0C 0x31bffa
    HEADER_INLINE virtual unsigned int getTime() const; // slot +0x10 0x31bff0
    HEADER_INLINE virtual void setTime(unsigned int); // slot +0x14 0x31bfe0
    HEADER_INLINE virtual void stop(); // slot +0x18 0x31bfd6
    HEADER_INLINE virtual void start(); // slot +0x1C 0x31bfcc
    HEADER_INLINE virtual void setSpeed(float); // slot +0x20 0x31bfbc
    HEADER_INLINE virtual float getSpeed() const; // slot +0x24 0x31bfb2
    HEADER_INLINE virtual bool isStopped() const; // slot +0x28 0x31bfa2
    HEADER_INLINE virtual void tick(); // slot +0x2C 0x31bf98
};
}
SIZE_IS(glitch::CTimer, 0x8);
