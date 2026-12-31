#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ITimelineController.h"
#include "glitch/collada/SLibraryAnimationClips.h"

namespace glitch { namespace collada {
// size 0x4C
struct CTimelineController : glitch::scene::ITimelineController {
    virtual void update(int); // slot +0x00 0x2f037e
    virtual ~CTimelineController(); // slot +0x04 0x2f0564
    virtual void jumpTo(int); // slot +0x0C 0x2f0210
    virtual void setClip(int); // slot +0x10 0x2f0238
    virtual int setClip(const char *); // slot +0x14 0x2f01d6
    virtual int getClipIndex(const char *) const; // slot +0x18 0x2f02ac
    HEADER_INLINE virtual int getClipCount() const; // slot +0x1C 0x2f05f6
    HEADER_INLINE virtual int getClipStart(int) const; // slot +0x20 0x2f060a
    HEADER_INLINE virtual int getClipEnd(int) const; // slot +0x24 0x2f0622
    HEADER_INLINE virtual int getClipLength(int) const; // slot +0x28 0x2f063a
    HEADER_INLINE virtual int getCurrentClipStart() const; // slot +0x2C 0x2f0678
    HEADER_INLINE virtual int getCurrentClipEnd() const; // slot +0x30 0x2f0692
    HEADER_INLINE virtual int getCurrentClipLength() const; // slot +0x34 0x2f06ac
    HEADER_INLINE virtual int getCurrentClipIndex() const; // slot +0x38 0x2f06de
    HEADER_INLINE virtual const char *getClipName(int) const; // slot +0x3C 0x2f06c6
    HEADER_INLINE virtual void setLoop(bool); // slot +0x40 0x2f05dc
    HEADER_INLINE virtual bool getLoop() const; // slot +0x44 0x2f05ea
    HEADER_INLINE virtual void setScale(float); // slot +0x48 0x2f05ce
    HEADER_INLINE virtual float getScale() const; // slot +0x4C 0x2f05c2
    HEADER_INLINE virtual void setRange(int, int, bool); // slot +0x50 0x2f0718

    CTimelineController(); // 0x2f02fa
    FORCE_INLINE float getProgress() const { return (m_unk_2C - m_unk_20) / m_unk_24; } // place in the clip, 0 to 1

    FORCE_INLINE void setAnimationClips(const glitch::collada::SLibraryAnimationClips *clips)
    {
        m_libraryAnimationClips = clips;
        if (clips && clips->m_unk_0) {
            setClip(0);
        } else {
            m_unk_10 = 0;
            m_unk_14 = 1;
        }
    }

    bool m_loop; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_scale; // +0x30
    const glitch::collada::SLibraryAnimationClips *m_libraryAnimationClips; // +0x34
    int m_currentClipIndex; // +0x38
    bool m_unk_3C; // +0x3C
    bool m_unk_3D; // +0x3D
    int m_unk_40; // +0x40
};
}}
SIZE_IS(glitch::collada::CTimelineController, 0x4C);
AT(glitch::collada::CTimelineController, m_loop, 0x18);
AT(glitch::collada::CTimelineController, m_scale, 0x30);
AT(glitch::collada::CTimelineController, m_unk_40, 0x40);
