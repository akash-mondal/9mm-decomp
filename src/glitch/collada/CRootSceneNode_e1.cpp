#include "glitch/collada/CRootSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/collada/CSkinnedMesh.h"
#include "glitch/collada/CResFile.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CRootSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x72656164);
}

void glitch::collada::CRootSceneNode::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    glitch::scene::ISceneNode::deserializeAttributes(attributes, attributeReadWriteOptions);
}

void glitch::collada::CRootSceneNode::addCamera(glitch::collada::CCameraSceneNode *cameraSceneNode)
{
    m_unk_158.push_back(cameraSceneNode);
}

void glitch::collada::CRootSceneNode::addMorphingMesh(glitch::collada::CMorphingMesh *morphingMesh)
{
    m_unk_150.push_back(morphingMesh);
}

void glitch::collada::CRootSceneNode::addLight(glitch::collada::CLightSceneNode *lightSceneNode)
{
    m_unk_170.push_back(lightSceneNode);
}

void glitch::collada::CRootSceneNode::addParticleSystem(glitch::collada::IParticleSystemSceneNode *particleSystemSceneNode)
{
    m_unk_140.push_back(particleSystemSceneNode);
}

void glitch::collada::CRootSceneNode::attachSkin(glitch::collada::CSkinnedMesh *skinnedMesh)
{
    if (m_unk_190) {
        skinnedMesh->attach(this);
    } else {
        m_unk_148.push_back(skinnedMesh);
    }
}

char *glitch::collada::CRootSceneNode::getUID() const
{
    glitch::collada::CResFile *resFile = m_colladaDatabase.m_resFile;
    if (resFile) {
        return const_cast<char *>(resFile->m_unk_C.c_str());
    }
    return 0;
}
