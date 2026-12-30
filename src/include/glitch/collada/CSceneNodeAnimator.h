#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/ISceneNodeAnimator.h"

namespace glitch { namespace collada {
// size 0x60
struct CSceneNodeAnimator : glitch::collada::ISceneNodeAnimator {
    struct SBinding;
    // size about 0x10 (never allocated alone)
    struct SBinding {

        int m_unk_0; // +0x0
        void *m_unk_4; // +0x4
        glitch::collada::animation_track::CApplicatorInfo *m_unk_8; // +0x8
        int m_unk_C; // +0xC
    };
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2eaf3a
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2eae8c
    virtual ~CSceneNodeAnimator(); // slot +0x08 0x2eb732
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x2eae78
    virtual void updateTime(unsigned int); // slot +0x14 0x2eb36a
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x2eae92
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x2eb422
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x2eb246
    virtual const glitch::collada::SChannel *getAnimationTrack(int); // slot +0x54 0x2eaeea
    virtual const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(int); // slot +0x58 0x2eb0e6
    virtual void setTarget(int, void *, const glitch::collada::animation_track::CApplicatorInfo *); // slot +0x68 0x2eb118
    virtual const char *getBindURI(int); // slot +0x6C 0x2eb0fe
    virtual int getTargetCount(); // slot +0x70 0x2eb234
    virtual int getTargetSize(int); // slot +0x74 0x2eae54
    virtual int getTargetsSize(); // slot +0x78 0x2eb1f0
    virtual void getAnimationValue(int, int, void *); // slot +0x7C 0x2eb178
    virtual void addAnimationTrack(glitch::collada::SAnimation *); // slot +0x88 0x2eaf02
    virtual void removeAnimationTrack(glitch::collada::SAnimation *); // slot +0x8C 0x2eb396
    virtual void removeAnimationTracks(); // slot +0x90 0x2eae9a

    CSceneNodeAnimator(const glitch::collada::CColladaDatabase &, glitch::collada::SLibraryAnimationClips &); // 0x2eb528
    int getAnimationData(int); // 0x2eb064

    int m_unk_24; // +0x24
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x28
    float m_blendOutWeight; // +0x30
    bool m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    glitch::collada::SLibraryAnimationClips *m_libraryAnimationClips; // +0x40
    std::vector<glitch::collada::CSceneNodeAnimator::SBinding, glitch::core::SAllocator<glitch::collada::CSceneNodeAnimator::SBinding> > m_unk_44; // +0x44
    int m_unk_50; // +0x50
    boost::intrusive_ptr<glitch::collada::CAnimationBlock> m_unk_54; // +0x54
};
}}
SIZE_IS(glitch::collada::CSceneNodeAnimator, 0x60);
AT(glitch::collada::CSceneNodeAnimator, m_unk_24, 0x24);
AT(glitch::collada::CSceneNodeAnimator, m_unk_3C, 0x3C);
AT(glitch::collada::CSceneNodeAnimator, m_unk_54, 0x54);
SIZE_IS(glitch::collada::CSceneNodeAnimator::SBinding, 0x10); // estimated
AT(glitch::collada::CSceneNodeAnimator::SBinding, m_unk_0, 0x0);
AT(glitch::collada::CSceneNodeAnimator::SBinding, m_unk_C, 0xC);
