#include "glitch/scene/CSceneCollisionManager.h"
#include "functions.h"
#include "globals.h"

glitch::scene::CSceneCollisionManager::~CSceneCollisionManager()
{
    if (m_videoDriver) {
        m_videoDriver->drop();
    }
}
