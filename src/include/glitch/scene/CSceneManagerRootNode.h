#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CEmptySceneNode.h"

namespace glitch { namespace scene {
// size 0x138
struct CSceneManagerRootNode : glitch::scene::CEmptySceneNode {
    virtual bool serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x352cbe
    virtual bool deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x352cd4
    virtual ~CSceneManagerRootNode(); // slot +0x08 0x355298
    virtual int getType() const; // slot +0xBC 0x34e958

    CSceneManagerRootNode(glitch::scene::CSceneManager *); // 0x353b84
};
}}
SIZE_IS(glitch::scene::CSceneManagerRootNode, 0x138);
