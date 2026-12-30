#include "glitch/collada/detail/CColladaHardwareQuatSkinTechnique.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::detail::CColladaHardwareQuatSkinTechnique::attach(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}
