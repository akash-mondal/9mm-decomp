#include "game/CComponentLevelProperties.h"
#include "game/CContainerSounds__.h"
#include "game/CContainerAmbient.h"
#include "game/CContainerWeapon.h"
#include "game/CContainerAmmo.h"
#include "game/CContainerWeaponVariation.h"
#include "game/CContainerGroup.h"
#include "game/CMemoryStream.h"

CComponentLevelProperties::CComponentLevelProperties()
{
}

DEFINED_IN_HEADER(CComponentLevelProperties::~CComponentLevelProperties() {})

void CComponentLevelProperties::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_color.Red = stream->ReadChar();
    m_color.Green = stream->ReadChar();
    m_color.Blue = stream->ReadChar();
    m_color.Alpha = stream->ReadChar();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    stream->ReadString(m_unk_1C);

    const int soundCount = stream->ReadInt();
    m_unk_20.clear();
    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_20.push_back(CContainerSounds__());
        stream->ReadString(m_unk_20.back().m_unk_0);
    }

    const int ambientCount = stream->ReadInt();
    m_unk_2C.clear();
    for (int i = 0; i < ambientCount; ++i)
    {
        m_unk_2C.push_back(CContainerAmbient());
        m_unk_2C.back().Load(stream);
    }

    const int weaponCount = stream->ReadInt();
    m_unk_38.clear();
    for (int i = 0; i < weaponCount; ++i)
    {
        m_unk_38.push_back(CContainerWeapon());
        m_unk_38.back().m_unk_0 = stream->ReadInt();
    }

    const int ammoCount = stream->ReadInt();
    m_unk_44.clear();
    for (int i = 0; i < ammoCount; ++i)
    {
        m_unk_44.push_back(CContainerAmmo());
        m_unk_44.back().Load(stream);
    }

    const int weaponVariationCount = stream->ReadInt();
    m_unk_50.clear();
    for (int i = 0; i < weaponVariationCount; ++i)
    {
        m_unk_50.push_back(CContainerWeaponVariation());
        m_unk_50.back().Load(stream);
    }

    const int groupCount = stream->ReadInt();
    m_unk_5C.clear();
    for (int i = 0; i < groupCount; ++i)
    {
        m_unk_5C.push_back(CContainerGroup());
        m_unk_5C.back().Load(stream);
    }

    m_unk_68 = stream->ReadChar() != '\0';
    m_unk_6C = stream->ReadFloat();
    m_unk_70 = stream->ReadFloat();
    m_unk_74 = stream->ReadFloat();
    m_unk_78 = stream->ReadFloat();
}

