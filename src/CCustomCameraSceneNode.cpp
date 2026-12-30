#include "game/CCustomCameraSceneNode.h"

extern "C" void __cxa_pure_virtual()
{
}

CCustomCameraSceneNode::CCustomCameraSceneNode(
    const glitch::collada::CColladaDatabase &database,
    glitch::collada::SCamera &camera)
    : glitch::collada::CCameraSceneNode(database, camera),
      m_unk_380(true)
{
}
