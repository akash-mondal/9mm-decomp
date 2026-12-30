#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIMeshViewer.h"

namespace glitch { namespace gui {
// size 0xD0
struct CGUIMeshViewer : glitch::gui::IGUIMeshViewer {
    virtual ~CGUIMeshViewer(); // slot +0x00 0x30b810
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x30b718
    virtual void draw(); // slot +0x20 0x30b328
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &); // slot +0x7C 0x30b2fa
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMesh() const; // slot +0x80 0x30b1fe
    virtual void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &); // slot +0x84 0x30b21c
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial() const; // slot +0x88 0x30b1e0

    CGUIMeshViewer(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30b248

    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_BC; // +0xBC
    boost::intrusive_ptr<glitch::scene::IAnimatedMesh> m_mesh; // +0xC0
};
}}
SIZE_IS(glitch::gui::CGUIMeshViewer, 0xD0);
AT(glitch::gui::CGUIMeshViewer, m_mesh, 0xC0);
