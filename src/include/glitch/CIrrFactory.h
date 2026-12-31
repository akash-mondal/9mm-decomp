#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x4 (never allocated alone)
struct CIrrFactory {
    virtual ~CIrrFactory(); // slot +0x00 0x2b2c90
    virtual boost::intrusive_ptr<glitch::io::IFileSystem> createFileSystem(); // slot +0x08 0x2b2c32
    virtual glitch::scene::CSceneManager *createSceneManager(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::io::IFileSystem> &, glitch::gui::ICursorControl *, glitch::gui::IGUIEnvironment *); // slot +0x0C 0x2b2be8
    virtual glitch::gui::CGUIEnvironment *createGUIEnvironment(const boost::intrusive_ptr<glitch::io::IFileSystem> &, glitch::video::IVideoDriver *, glitch::IOSOperator *); // slot +0x10 0x2b2bae

    CIrrFactory(); // 0x2b2b9a
    static glitch::CIrrFactory *getInstance(); // 0x2b2c9e

    static glitch::CIrrFactory *s_instance[2]; // 0x51a820
};
}
SIZE_IS(glitch::CIrrFactory, 0x4); // estimated
