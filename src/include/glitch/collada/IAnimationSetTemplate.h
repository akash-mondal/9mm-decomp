#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct IAnimationSetTemplate {
    virtual ~IAnimationSetTemplate() {} // slot +0x00
    virtual bool isAnimationExist(const glitch::collada::SChannel *) = 0; // slot +0x08
    virtual bool getDefaultValue(const glitch::collada::SChannel *, void **) const = 0; // slot +0x0C
    void addChannels(std::vector<const glitch::collada::SChannel *, glitch::core::SAllocator<const glitch::collada::SChannel *> > *, std::vector<const glitch::collada::CAnimationTrackEx *, glitch::core::SAllocator<const glitch::collada::CAnimationTrackEx *> > *); // 0x3a5d9e
    void setUnAdded(); // 0x3a5e88

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::IAnimationSetTemplate, 0xC); // estimated
AT(glitch::collada::IAnimationSetTemplate, m_unk_8, 0x8);
