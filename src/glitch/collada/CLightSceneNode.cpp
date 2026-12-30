#include "glitch/collada/CLightSceneNode.h"
#include "functions.h"
#include "globals.h"

char *glitch::collada::CLightSceneNode::getUID() const
{
    return reinterpret_cast<char *>(m_light->m_unk_0);
}

glitch::collada::CLightSceneNode::~CLightSceneNode()
{
}
