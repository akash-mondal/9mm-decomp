#include "game/CCustomCameraSceneNode.h"
#include "functions.h"
#include "globals.h"

CCustomCameraSceneNode::CCustomCameraSceneNode(
    const glitch::collada::CColladaDatabase &database,
    glitch::collada::SCamera &camera)
    : glitch::collada::CCameraSceneNode(database, camera),
      m_unk_380(true)
{
}

CCustomCameraSceneNode::~CCustomCameraSceneNode()
{
}
