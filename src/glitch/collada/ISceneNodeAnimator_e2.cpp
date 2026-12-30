#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::ISceneNodeAnimator::onBind(glitch::scene::ISceneNode *sceneNode)
{
    if (m_rootSceneNode != static_cast<glitch::collada::CRootSceneNode *>(sceneNode)) {
        m_rootSceneNode = static_cast<glitch::collada::CRootSceneNode *>(sceneNode);
        if (getTargetCount()) {
            forceBind();
        }
    }
}
