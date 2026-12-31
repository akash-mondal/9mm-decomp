#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct IAnimationSetTemplate {
    // the name is a guess
    struct SChannelTemplate {
        bool m_isAdded; // +0x0
        unsigned long m_type; // +0x4
        glitch::scene::ISceneNode *m_sceneNode; // +0x8
        glitch::collada::SChannel *m_channel; // +0xC
    };
    virtual ~IAnimationSetTemplate(); // slot +0x00
    virtual bool isAnimationExist(const glitch::collada::SChannel *) = 0; // slot +0x08
    virtual bool getDefaultValue(const glitch::collada::SChannel *, void **) const = 0; // slot +0x0C
    void addChannels(std::vector<const glitch::collada::SChannel *, glitch::core::SAllocator<const glitch::collada::SChannel *> > *, std::vector<const glitch::collada::CAnimationTrackEx *, glitch::core::SAllocator<const glitch::collada::CAnimationTrackEx *> > *); // 0x3a5d9e
    void setUnAdded(); // 0x3a5e88

    std::vector<SChannelTemplate *, glitch::core::SAllocator<SChannelTemplate *> > m_channels; // +0x4
};
}}
SIZE_IS(glitch::collada::IAnimationSetTemplate, 0x10); // estimated
AT(glitch::collada::IAnimationSetTemplate, m_channels, 0x4);
