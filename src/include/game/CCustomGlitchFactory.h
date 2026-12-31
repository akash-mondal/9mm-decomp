#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/CIrrFactory.h"

// size about 0x4 (never allocated alone)
struct CCustomGlitchFactory : glitch::CIrrFactory {
    HEADER_INLINE virtual ~CCustomGlitchFactory() HEADER_EMPTY_BODY // slot +0x00 0x298ac
    virtual boost::intrusive_ptr<glitch::io::IFileSystem> createFileSystem(); // slot +0x08 0x29796
    virtual glitch::scene::CSceneManager *createSceneManager(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::io::IFileSystem> &, glitch::gui::ICursorControl *, glitch::gui::IGUIEnvironment *); // slot +0x0C 0x297e4
};
SIZE_IS(CCustomGlitchFactory, 0x4); // estimated
