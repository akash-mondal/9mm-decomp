#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CCameraSceneNode.h"

// size 0x38C
struct CCustomCameraSceneNode : glitch::collada::CCameraSceneNode {
    virtual ~CCustomCameraSceneNode(); // slot +0x08 0x119f1e
    virtual bool onRegisterSceneNode(); // slot +0x10 0x119c4a

    CCustomCameraSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SCamera &); // 0x119fa8

    char pad_380[4]; // +0x380
};
SIZE_IS(CCustomCameraSceneNode, 0x38C);
