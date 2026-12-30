#include "game/CContainerWeaponVariation.h"
#include "game/CMemoryStream.h"
#include "game/CContainerPrimaryWeapon.h"
#include "game/CContainerSecondaryWeapon.h"

CContainerWeaponVariation& CContainerWeaponVariation::operator=(const CContainerWeaponVariation& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_C = other.m_unk_C;
    return *this;
}

CContainerWeaponVariation::CContainerWeaponVariation()
{
}

CContainerWeaponVariation::~CContainerWeaponVariation()
{
}

__attribute__((noinline, optnone))
CContainerWeaponVariation::CContainerWeaponVariation(const CContainerWeaponVariation& other)
    : m_unk_0(other.m_unk_0), m_unk_C(other.m_unk_C)
{
}

void CContainerWeaponVariation::Load(CMemoryStream* stream)
{
    const int primaryCount = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < primaryCount; ++i)
    {
        m_unk_0.push_back(CContainerPrimaryWeapon());
        m_unk_0.back().Load(stream);
    }

    const int secondaryCount = stream->ReadInt();
    m_unk_C.clear();
    for (int i = 0; i < secondaryCount; ++i)
    {
        m_unk_C.push_back(CContainerSecondaryWeapon());
        m_unk_C.back().Load(stream);
    }
}
