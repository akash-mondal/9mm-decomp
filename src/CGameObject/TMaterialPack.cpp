#include "game/CGameObject.h"

CGameObject::TMaterialPack::~TMaterialPack()
{
}

CGameObject::TMaterialPack &CGameObject::TMaterialPack::operator=(const CGameObject::TMaterialPack &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}
