#include "glitch/collada/detail/CColladaHardwareMatrixSkinTechnique.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::detail::CColladaHardwareMatrixSkinTechnique::attach(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}
