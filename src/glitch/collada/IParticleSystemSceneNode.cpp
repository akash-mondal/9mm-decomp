#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"

glitch::scene::ISceneNode *glitch::collada::IParticleSystemSceneNode::clone()
{
    return 0;
}

void glitch::collada::IParticleSystemSceneNode::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    glitch::scene::ISceneNode::deserializeAttributes(attributes, attributeReadWriteOptions);
}

void glitch::collada::IParticleSystemSceneNode::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
    glitch::scene::ISceneNode::serializeAttributes(attributes, attributeReadWriteOptions);
}

unsigned int glitch::collada::IParticleSystemSceneNode::getMaterialCount() const
{
    return (reinterpret_cast<int>(&*m_unk_140.end()) - reinterpret_cast<int>(&*m_unk_140.begin())) >> 2;
}

glitch::collada::IParticleSystemSceneNode::~IParticleSystemSceneNode()
{
}
