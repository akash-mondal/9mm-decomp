#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaFactory.h"

// size about 0x4 (never allocated alone)
struct CCustomColladaFactory : glitch::collada::CColladaFactory {
    HEADER_INLINE virtual ~CCustomColladaFactory() HEADER_EMPTY_BODY // slot +0x00 0x2b1a2
    virtual glitch::collada::CCameraSceneNode *createCameraNode(const glitch::collada::CColladaDatabase &, glitch::collada::SCamera *); // slot +0x44 0x2b116
};
SIZE_IS(CCustomColladaFactory, 0x4); // estimated
