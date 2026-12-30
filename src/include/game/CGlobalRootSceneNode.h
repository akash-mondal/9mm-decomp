#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CEmptySceneNode.h"

// size 0x144
struct CGlobalRootSceneNode : glitch::scene::CEmptySceneNode {
    virtual ~CGlobalRootSceneNode(); // slot +0x08 0x2d0a8
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2c6ea

    CGlobalRootSceneNode(int); // 0x2c7d2

    char pad_130[8]; // +0x130
    int m_unk_138; // +0x138
};
SIZE_IS(CGlobalRootSceneNode, 0x144);
AT(CGlobalRootSceneNode, m_unk_138, 0x138);
