#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/ISceneNodeAnimator.h"

namespace glitch { namespace collada {
// size about 0x60 (never allocated alone)
struct CSceneNodeAnimatorSet : glitch::collada::ISceneNodeAnimator {
    virtual ~CSceneNodeAnimatorSet(); // slot +0x08 0x2ed57e
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x2ec444
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x2ec718
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x2ec980
    virtual const glitch::collada::SChannel *getAnimationTrack(int); // slot +0x54 0x2ec532
    virtual const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(int); // slot +0x58 0x2ec51e
    virtual void setTarget(int, void *, const glitch::collada::animation_track::CApplicatorInfo *); // slot +0x68 0x2ec546
    virtual const char *getBindURI(int); // slot +0x6C 0x2ec960
    virtual int getTargetCount(); // slot +0x70 0x2ec510
    virtual int getTargetSize(int); // slot +0x74 0x2ec5f6
    virtual int getTargetsSize(); // slot +0x78 0x2ec5b8
    virtual void getAnimationValue(int, int, void *); // slot +0x7C 0x2ec626
    virtual void setCurrentAnimation(int); // slot +0x88 0x2ed268
    virtual void getIdentityValue(int, void *); // slot +0x8C 0x2ec458

    CSceneNodeAnimatorSet(const boost::intrusive_ptr<glitch::collada::CAnimationSet> &); // 0x2ed1be
    int getCurrentAnimation() const; // 0x2ec438
    int getAnimationData(int); // 0x2ec484
    void init(const boost::intrusive_ptr<glitch::collada::CAnimationSet> &); // 0x2ed0c8

    boost::intrusive_ptr<glitch::collada::CAnimationSet> m_animationSet; // +0x24
    std::vector<void *, glitch::core::SAllocator<void *> > m_unk_28; // +0x28
    std::vector<glitch::collada::animation_track::CApplicatorInfo *, glitch::core::SAllocator<glitch::collada::animation_track::CApplicatorInfo *> > m_unk_34; // +0x34
    std::vector<int, glitch::core::SAllocator<int> > m_unk_40; // +0x40
    int m_unk_4C; // +0x4C
    int m_currentAnimation; // +0x50
    boost::intrusive_ptr<glitch::collada::CAnimationBlock> m_unk_54; // +0x54
};
}}
SIZE_IS(glitch::collada::CSceneNodeAnimatorSet, 0x60); // estimated
AT(glitch::collada::CSceneNodeAnimatorSet, m_animationSet, 0x24);
AT(glitch::collada::CSceneNodeAnimatorSet, m_unk_40, 0x40);
AT(glitch::collada::CSceneNodeAnimatorSet, m_unk_54, 0x54);
