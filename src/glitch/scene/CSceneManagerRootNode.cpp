#include "glitch/scene/CSceneManagerRootNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CSceneManagerRootNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x72676d73);
}

void glitch::scene::CSceneManagerRootNode::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    m_sceneManager->deserializeAttributes(attributes, attributeReadWriteOptions);
}

void glitch::scene::CSceneManagerRootNode::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
    m_sceneManager->serializeAttributes(attributes, attributeReadWriteOptions);
}

glitch::scene::CSceneManagerRootNode::~CSceneManagerRootNode()
{
}
