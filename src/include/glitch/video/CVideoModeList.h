#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/video/IVideoModeList.h"

namespace glitch { namespace video {
// size about 0x20 (never allocated alone)
struct CVideoModeList : glitch::video::IVideoModeList {
    struct SVideoMode;
    // size about 0xC (never allocated alone)
    struct SVideoMode {

        glitch::core::dimension2di m_unk_0; // +0x0
        int m_unk_8; // +0x8
        bool operator==(const SVideoMode &other) const { return m_unk_0.Width == other.m_unk_0.Width && m_unk_0.Height == other.m_unk_0.Height && m_unk_8 == other.m_unk_8; }
        bool operator<(const SVideoMode &other) const
        {
            return m_unk_0.Width < other.m_unk_0.Width || (m_unk_0.Width == other.m_unk_0.Width && (m_unk_0.Height < other.m_unk_0.Height || (m_unk_0.Height == other.m_unk_0.Height && m_unk_8 < other.m_unk_8)));
        }
    };
    HEADER_INLINE virtual ~CVideoModeList() HEADER_EMPTY_BODY // slot +0x00 0x31beee
    virtual int getVideoModeCount() const; // slot +0x0C 0x38ba88
    virtual glitch::core::dimension2di getVideoModeResolution(int) const; // slot +0x10 0x38bad0
    virtual int getVideoModeDepth(int) const; // slot +0x14 0x38baa0
    virtual const glitch::core::dimension2di &getDesktopResolution() const; // slot +0x18 0x38ba70
    virtual int getDesktopDepth() const; // slot +0x1C 0x38ba7c

    CVideoModeList(); // 0x38bb98
    void addMode(const glitch::core::dimension2di &, int); // 0x38bb08

    std::vector<glitch::video::CVideoModeList::SVideoMode, glitch::core::SAllocator<glitch::video::CVideoModeList::SVideoMode> > m_unk_8; // +0x8
    glitch::core::dimension2di m_desktopResolution; // +0x14
    int m_desktopDepth; // +0x1C
};
}}
SIZE_IS(glitch::video::CVideoModeList, 0x20); // estimated
AT(glitch::video::CVideoModeList, m_unk_8, 0x8);
SIZE_IS(glitch::video::CVideoModeList::SVideoMode, 0xC); // estimated
AT(glitch::video::CVideoModeList::SVideoMode, m_unk_0, 0x0);
AT(glitch::video::CVideoModeList::SVideoMode, m_unk_8, 0x8);
