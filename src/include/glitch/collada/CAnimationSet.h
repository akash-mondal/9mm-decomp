#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/IAnimationSetTemplate.h"

namespace glitch { namespace collada {
// size 0x68
struct CAnimationSet : glitch::IReferenceCounted {
    enum E_MISMATCH_BEHAVIOR { EMB_0 = 0 }; // values seen in the code, names unknown
    struct SBinding;
    // size about 0xC (never allocated alone)
    struct SBinding {

        SBinding() : m_unk_0(0), m_unk_4(0), m_unk_8(0) {} // only inlined in the original

        int m_unk_0; // +0x0, 1 constant, 2 animated
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    HEADER_INLINE virtual ~CAnimationSet() HEADER_BODY({ delete m_animationSetTemplate; }) // slot +0x00 0x2ee95c
    virtual int addAnimation(const glitch::collada::SAnimation *); // slot +0x0C 0x2ecb52
    virtual bool remAnimation(const glitch::collada::SAnimation *); // slot +0x10 0x2ec3e4
    virtual const glitch::collada::SChannel *getChannel(unsigned int); // slot +0x14 0x2ec5a6
    virtual const glitch::collada::SChannel *getChannel(unsigned int) const; // slot +0x18 0x2ec45e
    HEADER_INLINE virtual void setMismatchBehavior(glitch::collada::CAnimationSet::E_MISMATCH_BEHAVIOR); // slot +0x1C 0x2ed63c
    virtual const glitch::collada::SChannel *getAnimationTrack(int) const; // slot +0x20 0x2ec3ec
    virtual const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(int); // slot +0x24 0x2ec614
    virtual int addAnimationLibrary(const char *); // slot +0x28 0x2ec8aa
    virtual int addAnimationLibrary(const glitch::collada::CColladaDatabase &); // slot +0x2C 0x2ecb26
    virtual void remAnimationLibrary(glitch::collada::CColladaDatabase &); // slot +0x30 0x2ec42c
    virtual void remAnimationLibrary(int); // slot +0x34 0x2ec432
    virtual void compile(); // slot +0x38 0x2ecd9a

    CAnimationSet() throw() : m_mismatchBehavior(EMB_0), m_animationSetTemplate(0) {} // 0x2d476
    int getAnimationCount() const; // 0x2ec3fa
    unsigned long getAnimatedTrackCount() const; // 0x2ec40c
    glitch::collada::CColladaDatabase *getDatabase(int); // 0x2ec418
    glitch::collada::CAnimationSet::SBinding *getBinding(int) const; // 0x2ec470
    // only inlined in the original
    int getAnimationStart(unsigned int index) const { return index < m_unk_40.size() ? m_unk_40[index] : 0; }
    int getAnimationEnd(unsigned int index) const { return index < m_unk_4C.size() ? m_unk_4C[index] : 0; }
    int getAnimationLength(unsigned int index) const { return index < m_unk_58.size() ? m_unk_58[index] : 0; }
    void CompileInternal(); // 0x2ecc76

    glitch::collada::CAnimationSet::E_MISMATCH_BEHAVIOR m_mismatchBehavior; // +0x8
    std::vector<const glitch::collada::SChannel *, glitch::core::SAllocator<const glitch::collada::SChannel *> > m_unk_C; // +0xC
    std::vector<const glitch::collada::CAnimationTrackEx *, glitch::core::SAllocator<const glitch::collada::CAnimationTrackEx *> > m_unk_18; // +0x18
    std::vector<glitch::collada::CColladaDatabase, glitch::core::SAllocator<glitch::collada::CColladaDatabase> > m_unk_24; // +0x24
    std::vector<glitch::collada::CAnimationSet::SBinding, glitch::core::SAllocator<glitch::collada::CAnimationSet::SBinding> > m_unk_30; // +0x30
    unsigned long m_animatedTrackCount; // +0x3C
    std::vector<int, glitch::core::SAllocator<int> > m_unk_40; // +0x40
    std::vector<int, glitch::core::SAllocator<int> > m_unk_4C; // +0x4C
    std::vector<int, glitch::core::SAllocator<int> > m_unk_58; // +0x58
    glitch::collada::IAnimationSetTemplate *m_animationSetTemplate; // +0x64
};
}}
SIZE_IS(glitch::collada::CAnimationSet, 0x68);
AT(glitch::collada::CAnimationSet, m_mismatchBehavior, 0x8);
AT(glitch::collada::CAnimationSet, m_animatedTrackCount, 0x3C);
AT(glitch::collada::CAnimationSet, m_animationSetTemplate, 0x64);
SIZE_IS(glitch::collada::CAnimationSet::SBinding, 0xC); // estimated
AT(glitch::collada::CAnimationSet::SBinding, m_unk_0, 0x0);
AT(glitch::collada::CAnimationSet::SBinding, m_unk_8, 0x8);
