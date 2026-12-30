#include "glitch/scene/CDefaultSceneNodeFactory.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CDefaultSceneNodeFactory::getCreatableSceneNodeTypeCount() const
{
    return (reinterpret_cast<int>(&*m_unk_8.end()) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 3;
}
