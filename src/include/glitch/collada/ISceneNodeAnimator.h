#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/collada/CEventsManager.h"

namespace glitch { namespace collada {
// size about 0x2C (never allocated alone)
struct ISceneNodeAnimator : glitch::scene::ISceneNodeAnimator {
    enum E_INTERPOLATION_MODE { EIM_DEFAULT = 0, EIM_STEP = 1, EIM_LINEAR = 2 }; // names from the string table in the binary
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2f0958
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2f095e
    virtual ~ISceneNodeAnimator(); // slot +0x08 0x2f0dea
    virtual void updateTime(unsigned int); // slot +0x14 0x2f0c70
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x2f0964
    virtual void onBind(glitch::scene::ISceneNode *); // slot +0x28 0x2f2308
    virtual void onUnbind(glitch::scene::ISceneNode *); // slot +0x2C 0x2f0a8c
    virtual int getLength() const; // slot +0x48 0x2f096c
    virtual const glitch::collada::SChannel *getAnimationTrack(int) = 0; // slot +0x54
    virtual const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(int) = 0; // slot +0x58
    virtual bool hasCompatibleTarget(const glitch::collada::SChannel &); // slot +0x5C 0x2f0ab2
    virtual bool setCompatibleTarget(const glitch::collada::SChannel &, void *); // slot +0x60 0x2f0cda
    virtual void setTarget(const char *, void *); // slot +0x64 0x2f09c2
    virtual void setTarget(int, void *, const glitch::collada::animation_track::CApplicatorInfo *) = 0; // slot +0x68
    virtual const char *getBindURI(int) = 0; // slot +0x6C
    virtual int getTargetCount() = 0; // slot +0x70
    virtual int getTargetSize(int) = 0; // slot +0x74
    virtual int getTargetsSize() = 0; // slot +0x78
    virtual void getAnimationValue(int, int, void *) = 0; // slot +0x7C
    HEADER_INLINE virtual bool isTrackEnabled(int); // slot +0x80 0x11c028
    HEADER_INLINE virtual void onUnbindAll(); // slot +0x84 0x11c0c6

    ISceneNodeAnimator(); // 0x2f0c08
    HEADER_INLINE void setEventsTrack(const glitch::collada::SEventsTrack *); // 0x2ba942
    void forceUnbindAll(); // 0x2f0978
    void forceUnbind(const char *); // 0x2f0a26
    void forceBind(); // 0x2f0ea2

    typedef void (*EventCallback)(const glitch::collada::STriggeredEvent &, void *);

    FORCE_INLINE void setEventCallback(EventCallback callback, void *userData)
    {
        m_unk_1C = callback;
        m_playerAnimationComponent = userData;
        if (m_eventsManager)
            m_eventsManager->setCallback(callback, userData);
    }

    FORCE_INLINE void removeEventsManager()
    {
        if (m_eventsManager)
            m_eventsManager->drop();
        m_eventsManager = NULL;
    }

    glitch::collada::ISceneNodeAnimator::E_INTERPOLATION_MODE m_unk_C; // +0xC
    glitch::collada::CRootSceneNode *m_rootSceneNode; // +0x10
    int m_length; // +0x14
    glitch::collada::CEventsManager *m_eventsManager; // +0x18
    EventCallback m_unk_1C; // +0x1C
    void *m_playerAnimationComponent; // +0x20
};
}}
SIZE_IS(glitch::collada::ISceneNodeAnimator, 0x2C); // estimated
AT(glitch::collada::ISceneNodeAnimator, m_unk_C, 0xC);
AT(glitch::collada::ISceneNodeAnimator, m_eventsManager, 0x18);
AT(glitch::collada::ISceneNodeAnimator, m_playerAnimationComponent, 0x20);
