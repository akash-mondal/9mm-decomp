#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IEventReceiver.h"
#include "glitch/IObject.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace scene {
// size about 0x14 (never allocated alone)
struct ISceneNodeAnimator : glitch::io::IAttributeExchangingObject, glitch::IEventReceiver, glitch::IObject {
    virtual ~ISceneNodeAnimator(); // slot +0x08 0x36593e
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int) = 0; // slot +0x10
    virtual void updateTime(unsigned int); // slot +0x14 0x365774
    virtual glitch::scene::ISceneNodeAnimator *createClone() = 0; // slot +0x18
    virtual bool isEventReceiverEnabled() const; // slot +0x1C 0x36577a
    virtual bool onEvent(const glitch::SEvent &); // slot +0x20 0x36578c
    virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x365794
    virtual void onBind(glitch::scene::ISceneNode *); // slot +0x28 0x36579e
    virtual void onUnbind(glitch::scene::ISceneNode *); // slot +0x2C 0x3657a4
    virtual void setAnimationClip(int); // slot +0x30 0x3657aa
    virtual void setAnimationClip(const char *); // slot +0x34 0x3657be
    virtual void getAnimationClipIndex(const char *); // slot +0x38 0x3657d2
    virtual void setTimelineCtrl(glitch::scene::ITimelineController *); // slot +0x3C 0x3657e6
    virtual glitch::scene::ITimelineController *getTimelineCtrl() const; // slot +0x40 0x365824
    virtual glitch::scene::ITimelineController *getTimelineCtrl(); // slot +0x44 0x365830
    virtual int getLength() const; // slot +0x48 0x36583c
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x365844
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x36584a

    HEADER_INLINE ISceneNodeAnimator(); // 0x2f23c6

    glitch::scene::ITimelineController *m_timelineCtrl; // +0x8
};
}}
SIZE_IS(glitch::scene::ISceneNodeAnimator, 0x14); // estimated
AT(glitch::scene::ISceneNodeAnimator, m_timelineCtrl, 0x8);
