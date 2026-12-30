#include "game/CCollisionBody.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

void CCollisionBody::SetParentNode(glitch::scene::ISceneNode *value)
{
    m_parentSceneNode = value;
}

glitch::scene::ISceneNode *CCollisionBody::GetParentSceneNode() const
{
    return m_parentSceneNode;
}
