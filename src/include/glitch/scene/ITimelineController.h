#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ITimeController.h"

namespace glitch { namespace scene {
// size about 0x20 (never allocated alone)
struct ITimelineController : glitch::scene::ITimeController {
    ITimelineController() : m_unk_8(0) {}
    HEADER_INLINE virtual ~ITimelineController(); // slot +0x04 0x2f0848
    HEADER_INLINE virtual void jumpTo(int); // slot +0x0C 0x2f059e
    virtual void setClip(int) = 0; // slot +0x10
    virtual int setClip(const char *) = 0; // slot +0x14
    virtual int getClipIndex(const char *) const = 0; // slot +0x18
    virtual int getClipCount() const = 0; // slot +0x1C
    virtual int getClipStart(int) const = 0; // slot +0x20
    virtual int getClipEnd(int) const = 0; // slot +0x24
    virtual int getClipLength(int) const = 0; // slot +0x28
    virtual int getCurrentClipStart() const = 0; // slot +0x2C
    virtual int getCurrentClipEnd() const = 0; // slot +0x30
    virtual int getCurrentClipLength() const = 0; // slot +0x34
    virtual int getCurrentClipIndex() const = 0; // slot +0x38
    virtual const char *getClipName(int) const = 0; // slot +0x3C
    virtual void setLoop(bool) = 0; // slot +0x40
    HEADER_INLINE virtual bool getLoop() const; // slot +0x44 0x2f05ac
    HEADER_INLINE virtual void setScale(float); // slot +0x48 0x2f05b4
    HEADER_INLINE virtual float getScale() const; // slot +0x4C 0x2f05ba
    virtual void setRange(int, int, bool) = 0; // slot +0x50

    typedef void (*EndCallback)(glitch::scene::ITimelineController *, void *);

    FORCE_INLINE void setEndCallback(EndCallback callback, void *userData)
    {
        m_unk_8 = callback;
        m_unk_C = userData;
    }

    EndCallback m_unk_8; // +0x8
    void *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::scene::ITimelineController, 0x20); // estimated
