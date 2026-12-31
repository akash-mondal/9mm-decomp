#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/rect.h"

namespace glitch { namespace gui {
// size about 0x38 (never allocated alone)
struct ICursorControl : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~ICursorControl(); // slot +0x00 0x39a8da
    virtual void setVisible(bool) = 0; // slot +0x0C
    virtual bool isVisible() const = 0; // slot +0x10
    virtual void setPosition(const glitch::core::position2d<float> &) = 0; // slot +0x14
    virtual void setPosition(float, float) = 0; // slot +0x18
    virtual void setPosition(const glitch::core::position2d<int> &) = 0; // slot +0x1C
    virtual void setPosition(int, int) = 0; // slot +0x20
    virtual glitch::core::position2d<int> getPosition() = 0; // slot +0x24
    virtual glitch::core::position2d<float> getRelativePosition() = 0; // slot +0x28
    virtual void setReferenceRect(glitch::core::recti * = 0) = 0; // slot +0x2C

    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::core::dimension2di m_unk_10; // +0x10
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    glitch::core::recti m_unk_20; // +0x20
    glitch::CMacOSXDevice *m_macOSXDevice; // +0x30
    bool m_isVisible; // +0x34
    bool m_unk_35; // +0x35
    char pad_36[2]; // +0x36
};
}}
SIZE_IS(glitch::gui::ICursorControl, 0x38); // estimated
AT(glitch::gui::ICursorControl, m_unk_8, 0x8);
AT(glitch::gui::ICursorControl, m_unk_1C, 0x1C);
AT(glitch::gui::ICursorControl, m_unk_35, 0x35);
