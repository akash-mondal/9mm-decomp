#include "glitch/scene/CDefaultSceneNodeAnimatorFactory.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CDefaultSceneNodeAnimatorFactory::getCreateableSceneNodeAnimatorType(unsigned int value) const
{
    if (value <= 8) {
        return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(value);
    }
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(10);
}

unsigned int glitch::scene::CDefaultSceneNodeAnimatorFactory::getCreatableSceneNodeAnimatorTypeCount() const
{
    return 9;
}

glitch::scene::CDefaultSceneNodeAnimatorFactory::~CDefaultSceneNodeAnimatorFactory()
{
    if (m_cursorControl) {
        m_cursorControl->drop();
    }
}
