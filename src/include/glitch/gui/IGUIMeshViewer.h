#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xCC (never allocated alone)
struct IGUIMeshViewer : glitch::gui::IGUIElement {
    virtual ~IGUIMeshViewer(); // slot +0x00 0x30ba0c
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &) = 0; // slot +0x7C
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMesh() const = 0; // slot +0x80
    virtual void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &) = 0; // slot +0x84
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial() const = 0; // slot +0x88

    IGUIMeshViewer(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30b88e
};
}}
SIZE_IS(glitch::gui::IGUIMeshViewer, 0xCC); // estimated
