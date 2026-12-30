#include "glitch/collada/CSkinnedMeshSceneNode.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CSkinnedMeshSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x73656164);
}

void glitch::collada::CSkinnedMeshSceneNode::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
    glitch::scene::ISceneNode::serializeAttributes(attributes, attributeReadWriteOptions);
}

void glitch::collada::CSkinnedMeshSceneNode::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    glitch::scene::ISceneNode::deserializeAttributes(attributes, attributeReadWriteOptions);
}

glitch::collada::CSkinnedMeshSceneNode::~CSkinnedMeshSceneNode()
{
}
