#include "game/CComponentDebugDraw.h"
#include "game/CDebugDrawComponent.h"
#include "functions.h"
#include "globals.h"



DEFINED_IN_HEADER(CComponentDebugDraw::~CComponentDebugDraw() {})

void CDebugDrawComponent::DebugCapsule::operator=(const CDebugDrawComponent::DebugCapsule &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    m_unk_28 = other.m_unk_28;
    m_unk_2C = other.m_unk_2C;
    m_unk_30 = other.m_unk_30;
    m_unk_34 = other.m_unk_34;
    m_unk_38 = other.m_unk_38;
    m_unk_3C = other.m_unk_3C;
    m_unk_40 = other.m_unk_40;
    m_unk_44 = other.m_unk_44;
    m_unk_48 = other.m_unk_48;
    m_unk_4C = other.m_unk_4C;
    m_unk_50 = other.m_unk_50;
    m_unk_54 = other.m_unk_54;
    m_unk_58 = other.m_unk_58;
    m_unk_5C = other.m_unk_5C;
    m_unk_60 = other.m_unk_60;
    m_unk_64 = other.m_unk_64;
    m_unk_68 = other.m_unk_68;
    m_unk_6C = other.m_unk_6C;
    m_unk_70 = other.m_unk_70;
    m_unk_74 = other.m_unk_74;
    m_unk_78 = other.m_unk_78;
    m_unk_7C = other.m_unk_7C;
    m_unk_80 = other.m_unk_80;
    m_unk_84 = other.m_unk_84;
    m_unk_88 = other.m_unk_88;
    m_unk_8C = other.m_unk_8C;
}

CDebugDrawComponent::DebugCapsule::DebugCapsule(const CDebugDrawComponent::DebugCapsule &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    m_unk_28 = other.m_unk_28;
    m_unk_2C = other.m_unk_2C;
    m_unk_30 = other.m_unk_30;
    m_unk_34 = other.m_unk_34;
    m_unk_38 = other.m_unk_38;
    m_unk_3C = other.m_unk_3C;
    m_unk_40 = other.m_unk_40;
    m_unk_44 = other.m_unk_44;
    m_unk_48 = other.m_unk_48;
    m_unk_4C = other.m_unk_4C;
    m_unk_50 = other.m_unk_50;
    m_unk_54 = other.m_unk_54;
    m_unk_58 = other.m_unk_58;
    m_unk_5C = other.m_unk_5C;
    m_unk_60 = other.m_unk_60;
    m_unk_64 = other.m_unk_64;
    m_unk_68 = other.m_unk_68;
    m_unk_6C = other.m_unk_6C;
    m_unk_70 = other.m_unk_70;
    m_unk_74 = other.m_unk_74;
    m_unk_78 = other.m_unk_78;
    m_unk_7C = other.m_unk_7C;
    m_unk_80 = other.m_unk_80;
    m_unk_84 = other.m_unk_84;
    m_unk_88 = other.m_unk_88;
    m_unk_8C = other.m_unk_8C;
}

int CDebugDrawComponent::GetType() const
{
    return 0x24;
}

void CDebugDrawComponent::OnEvent(int value, const void *data)
{
}

void CDebugDrawComponent::SetMeleeCircle(float value, float value2)
{
    m_unk_68 = value;
    m_unk_70 = value2 * 0.017453292f;
}

void CDebugDrawComponent::SetVisiblityCircle(float value, float value2)
{
    m_unk_38 = value;
    m_unk_3C = value + value;
    m_unk_40 = value2 * 0.017453292f;
}
