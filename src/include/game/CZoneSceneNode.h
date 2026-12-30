#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CEmptySceneNode.h"

// size 0x13C
struct CZoneSceneNode : glitch::scene::CEmptySceneNode {
    HEADER_INLINE virtual ~CZoneSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x2d388
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2d214

    CZoneSceneNode(int, std::vector<glitch::scene::SViewFrustum> *); // 0x2d23e

    std::vector<glitch::scene::SViewFrustum> *m_zoneViewFrustums; // +0x130
};
SIZE_IS(CZoneSceneNode, 0x13C);
