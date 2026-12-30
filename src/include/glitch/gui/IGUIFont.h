#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIFont : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IGUIFont() HEADER_EMPTY_BODY // slot +0x00 0x306766
    virtual void vf_0C() = 0; // slot +0x0C
    virtual void vf_10() = 0; // slot +0x10
    virtual void vf_14() = 0; // slot +0x14
    virtual void vf_18() = 0; // slot +0x18
    virtual void vf_1C() = 0; // slot +0x1C
    virtual void vf_20() = 0; // slot +0x20
    virtual void vf_24() = 0; // slot +0x24
    HEADER_INLINE virtual int getType() const; // slot +0x28 0x30609c
    virtual void vf_2C() = 0; // slot +0x2C
    virtual void vf_30() = 0; // slot +0x30
    virtual void vf_34() = 0; // slot +0x34
    virtual void vf_38() = 0; // slot +0x38
    virtual void vf_3C() = 0; // slot +0x3C
    virtual void vf_40() = 0; // slot +0x40
    virtual void vf_44() = 0; // slot +0x44
};
}}
SIZE_IS(glitch::gui::IGUIFont, 0x8); // estimated
