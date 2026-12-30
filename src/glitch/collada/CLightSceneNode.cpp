#include "glitch/collada/CLightSceneNode.h"
#include "functions.h"
#include "globals.h"

char *glitch::collada::CLightSceneNode::getUID() const
{
    return const_cast<char *>(m_light->m_unk_0);
}

glitch::collada::CLightSceneNode::~CLightSceneNode()
{
}
