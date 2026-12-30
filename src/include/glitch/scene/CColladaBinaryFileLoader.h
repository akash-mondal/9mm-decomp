#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IMeshLoader.h"

namespace glitch { namespace scene {
// size 0x10
struct CColladaBinaryFileLoader : glitch::scene::IMeshLoader {
    virtual ~CColladaBinaryFileLoader(); // slot +0x00 0x33d498
    virtual bool isALoadableFileExtension(const char *) const; // slot +0x0C 0x33d474
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> createMesh(glitch::io::IReadFile *); // slot +0x10 0x33d3c2
    virtual bool createScene(glitch::io::IReadFile *); // slot +0x14 0x33d3ba

    CColladaBinaryFileLoader(glitch::scene::CSceneManager *, const boost::intrusive_ptr<glitch::io::IFileSystem> &); // 0x33d4ec

    glitch::scene::CSceneManager *m_sceneManager; // +0x8
    boost::intrusive_ptr<glitch::io::IFileSystem> m_fileSystem; // +0xC
};
}}
SIZE_IS(glitch::scene::CColladaBinaryFileLoader, 0x10);
AT(glitch::scene::CColladaBinaryFileLoader, m_sceneManager, 0x8);
AT(glitch::scene::CColladaBinaryFileLoader, m_fileSystem, 0xC);
