#include "game/CPool.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

void CPool::Init()
{
    Clear();
    Resize(m_unk_0);
}

void CPool::Resize(int value)
{
    CGameObject *gameObject;
    int number = m_unk_8;
    if (value > number) do {
        m_unk_8 = (int)(number + 1);
        gameObject = CreatePoolElement();
        m_unk_10.push_back(*&gameObject);
        number = m_unk_8;
    } while (number < value);
}
