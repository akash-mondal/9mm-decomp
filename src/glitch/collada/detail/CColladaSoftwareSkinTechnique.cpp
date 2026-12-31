#include "glitch/collada/detail/CColladaSoftwareSkinTechnique.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/STechnique.h"
#include "glitch/scene/ISceneNode.h"

bool glitch::collada::detail::CColladaSoftwareSkinTechnique::needOutputBuffer() const
{
    return 1;
}

void glitch::collada::detail::CColladaSoftwareSkinTechnique::attach(glitch::scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool glitch::collada::detail::CColladaSoftwareSkinTechnique::checkAvailability(const glitch::video::STechnique &technique) const
{
    return 1;
}
