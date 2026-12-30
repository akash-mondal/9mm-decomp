#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size 0x20
struct C2DDriver : glitch::IReferenceCounted {
    virtual ~C2DDriver(); // slot +0x00 0x3660c0

    C2DDriver(glitch::video::IVideoDriver *); // 0x365a76
    static void draw2DRectangle(glitch::video::IVideoDriver *, const glitch::core::recti &, const glitch::core::recti &, const glitch::video::SColor *, const glitch::core::recti *); // 0x3659cc
    void freeTextures(); // 0x3659da
    void init(); // 0x365ab6
    boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > get2DMaterial(const boost::intrusive_ptr<glitch::video::ITexture> &, bool); // 0x365bf8
    boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > set2DTexture(const boost::intrusive_ptr<glitch::video::ITexture> &, bool); // 0x365c90
    static boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > set2DTexture(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::ITexture> &, bool); // 0x365ce4
    void draw2DRectangle(const glitch::core::recti &, glitch::video::SColor, glitch::video::SColor, glitch::video::SColor, glitch::video::SColor, const glitch::core::recti *); // 0x365d22
    static void draw2DRectangle(glitch::video::IVideoDriver *, const glitch::core::recti &, glitch::video::SColor, glitch::video::SColor, glitch::video::SColor, glitch::video::SColor, const glitch::core::recti *); // 0x365dd2
    void draw2DRectangle(glitch::video::SColor, const glitch::core::recti &, const glitch::core::recti *); // 0x365dea
    static void draw2DRectangle(glitch::video::IVideoDriver *, glitch::video::SColor, const glitch::core::recti &, const glitch::core::recti *); // 0x365e94
    void draw2DImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &, const glitch::core::recti &, const glitch::core::recti *, const glitch::video::SColor *, bool); // 0x365eac
    static void draw2DImage(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &, const glitch::core::recti &, const glitch::core::recti *, const glitch::video::SColor *, bool); // 0x365f82
    void draw2DImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::position2d<int> &, const glitch::core::recti &, const glitch::core::recti *, glitch::video::SColor, bool); // 0x365fa2
    static void draw2DImage(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::position2d<int> &, const glitch::core::recti &, const glitch::core::recti *, glitch::video::SColor, bool); // 0x366056

    glitch::video::IVideoDriver *m_videoDriver; // +0x8
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *m_unk_C; // +0xC
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *m_unk_10; // +0x10
    unsigned short m_unk_14; // +0x14
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *m_unk_18; // +0x18
    unsigned short m_unk_1C; // +0x1C
    bool m_unk_1E; // +0x1E
};
}}
SIZE_IS(glitch::video::C2DDriver, 0x20);
AT(glitch::video::C2DDriver, m_videoDriver, 0x8);
AT(glitch::video::C2DDriver, m_unk_14, 0x14);
AT(glitch::video::C2DDriver, m_unk_1E, 0x1E);
