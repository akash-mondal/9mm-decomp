#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/video/IVideoModeList.h"

namespace glitch { namespace video {
// size about 0x78 (never allocated alone)
struct CVideoModeList : glitch::video::IVideoModeList {
    struct SVideoMode;
    // size about 0xC (never allocated alone)
    struct SVideoMode {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    virtual ~CVideoModeList(); // slot +0x00 0x31beee
    virtual int getVideoModeCount() const; // slot +0x0C 0x38ba88
    virtual int getVideoModeResolution(int) const; // slot +0x10 0x38bad0
    virtual int getVideoModeDepth(int) const; // slot +0x14 0x38baa0
    virtual int *getDesktopResolution() const; // slot +0x18 0x38ba70
    virtual int getDesktopDepth() const; // slot +0x1C 0x38ba7c

    CVideoModeList(); // 0x38bb98
    void addMode(const glitch::core::dimension2di &, int); // 0x38bb08

    std::vector<glitch::video::CVideoModeList::SVideoMode, glitch::core::SAllocator<glitch::video::CVideoModeList::SVideoMode> > m_unk_8; // +0x8
    int m_desktopResolution; // +0x14
    int m_unk_18; // +0x18
    int m_desktopDepth; // +0x1C
    int m_unk_20; // +0x20
    glitch::core::dimension2di m_unk_24; // +0x24
    char pad_2C[2]; // +0x2C
    bool m_unk_2E; // +0x2E
    char pad_2F[29]; // +0x2F
    int m_unk_4C; // +0x4C
    char pad_50[40]; // +0x50
};
}}
SIZE_IS(glitch::video::CVideoModeList, 0x78); // estimated
AT(glitch::video::CVideoModeList, m_unk_8, 0x8);
AT(glitch::video::CVideoModeList, m_unk_20, 0x20);
AT(glitch::video::CVideoModeList, m_unk_4C, 0x4C);
SIZE_IS(glitch::video::CVideoModeList::SVideoMode, 0xC); // estimated
AT(glitch::video::CVideoModeList::SVideoMode, m_unk_0, 0x0);
AT(glitch::video::CVideoModeList::SVideoMode, m_unk_8, 0x8);
