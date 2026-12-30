#include "glitch/scene/CSceneManager.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CSceneManager::notifyHierarchyChanged()
{
    m_unk_1A8 = 1;
    m_unk_1A9 = 1;
}
