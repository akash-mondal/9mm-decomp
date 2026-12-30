#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "game/CGameObject.h"
#include "glitch/video/SColor.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CBillboardSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c6c6962);
}
