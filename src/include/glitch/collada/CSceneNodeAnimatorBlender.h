#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/ISceneNodeAnimator.h"

namespace glitch { namespace collada {
// size about 0x78 (never allocated alone)
struct CSceneNodeAnimatorBlender : glitch::collada::ISceneNodeAnimator {
    virtual ~CSceneNodeAnimatorBlender(); // slot +0x08 0x2ec0ec
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x2eba4e
    virtual int getLength() const; // slot +0x48 0x2eba62
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x2ebc52
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x2ebb5c
    virtual const glitch::collada::SChannel *getAnimationTrack(int); // slot +0x54 0x2ebae6
    virtual const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(int); // slot +0x58 0x2ebad0
    virtual void setTarget(int, void *, const glitch::collada::animation_track::CApplicatorInfo *); // slot +0x68 0x2ebafc
    virtual const char *getBindURI(int); // slot +0x6C 0x2ebaba
    virtual int getTargetCount(); // slot +0x70 0x2ebaa4
    virtual int getTargetSize(int); // slot +0x74 0x2eba8e
    virtual int getTargetsSize(); // slot +0x78 0x2eba78
    virtual void getAnimationValue(int, int, void *); // slot +0x7C 0x2eba48
    virtual void compile(std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > *); // slot +0x88 0x2ebd38

    HEADER_INLINE CSceneNodeAnimatorBlender(); // 0xb59e0
    FORCE_INLINE void addAnimator(glitch::collada::ISceneNodeAnimator *animator)
    {
        m_unk_24 = true;
        animator->grab();
        m_unk_28.push_back(animator);
    }
    HEADER_INLINE void normalizeWeights(); // 0x11c032

    bool m_unk_24; // +0x24
    std::vector<glitch::collada::ISceneNodeAnimator *, glitch::core::SAllocator<glitch::collada::ISceneNodeAnimator *> > m_unk_28; // +0x28
    std::vector<float, glitch::core::SAllocator<float> > m_unk_34; // +0x34
    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > m_unk_40; // +0x40
    std::vector<void *, glitch::core::SAllocator<void *> > m_unk_4C; // +0x4C
    std::vector<void *, glitch::core::SAllocator<void *> > m_unk_58; // +0x58
    std::vector<glitch::collada::animation_track::CApplicatorInfo *, glitch::core::SAllocator<glitch::collada::animation_track::CApplicatorInfo *> > m_unk_64; // +0x64
};
}}
SIZE_IS(glitch::collada::CSceneNodeAnimatorBlender, 0x78); // estimated
AT(glitch::collada::CSceneNodeAnimatorBlender, m_unk_24, 0x24);
AT(glitch::collada::CSceneNodeAnimatorBlender, m_unk_40, 0x40);
AT(glitch::collada::CSceneNodeAnimatorBlender, m_unk_64, 0x64);
