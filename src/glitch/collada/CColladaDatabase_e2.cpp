#include "glitch/collada/CColladaDatabase.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/SCamera.h"

const char *glitch::collada::CColladaDatabase::getVersion() const
{
    return *static_cast<char ***>(m_resFile->m_file.m_unk_0)[8];
}

const glitch::collada::SLibraryAnimationClips *glitch::collada::CColladaDatabase::getAnimationClipLibrary() const
{
    return reinterpret_cast<glitch::collada::SLibraryAnimationClips *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x34);
}

int glitch::collada::CColladaDatabase::getAnimationClip(int value) const
{
    return value * 0xc + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x38);
}

glitch::collada::CCameraSceneNode *glitch::collada::CColladaDatabase::constructCamera(glitch::collada::SCamera *camera, glitch::collada::CRootSceneNode *rootSceneNode) const
{
    glitch::collada::CCameraSceneNode *cameraSceneNode = 0;
    if (camera) {
        cameraSceneNode = m_colladaFactory->createCameraNode(*this, camera);
        rootSceneNode->addCamera(cameraSceneNode);
    }
    return cameraSceneNode;
}
