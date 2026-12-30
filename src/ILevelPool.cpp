#include "game/ILevelPool.h"
#include "game/CGameObject.h"
#include "game/CPool.h"
#include "functions.h"
#include "globals.h"

CGameObject *ILevelPool::GetElementByIndex(int value, bool enabled, bool enabled2)
{
    CPool *pool = m_unk_C[value];
    return reinterpret_cast<CGameObject *>(pool->GetElement(enabled, enabled2));
}
