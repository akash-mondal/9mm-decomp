#include "glitch/ps/PSConstants.h"
#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"



glitch::collada::IParticleSystemSceneNode::~IParticleSystemSceneNode()
{
}

glitch::collada::IParticleSystemSceneNode::IParticleSystemSceneNode(const glitch::collada::CColladaDatabase &database, glitch::res::vector<glitch::res::String> *forces, glitch::collada::CRootSceneNode *root)
    : glitch::scene::ISceneNode(-1), glitch::collada::IObject(database), m_unk_124(false), m_unk_125(false), m_unk_126(false), m_unk_127(false),
      m_unk_130(0), m_unk_138(forces), m_rootSceneNode(root), m_unk_158(false)
{
    m_rootSceneNode->addParticleSystem(this);
    setAutomaticCulling(glitch::scene::ECT_FRUSTUM_BOX);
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

boost::intrusive_ptr<glitch::video::CMaterial> glitch::collada::IParticleSystemSceneNode::getMaterial(unsigned int index) const
{
    return m_unk_140[index];
}

glitch::scene::ISceneNode *glitch::collada::IParticleSystemSceneNode::clone()
{
    return 0;
}
