// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "game/CComponentMesh.h"
#include "game/CGameObject.h"
#include "game/CHighwayComponent.h"
#include "game/TMaterial.h"

CHighwayComponent::SegmentInfo &CHighwayComponent::SegmentInfo::operator=(const SegmentInfo &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_10 = other.m_unk_10;
    m_unk_1C = other.m_unk_1C;
    m_unk_28 = other.m_unk_28;
    return *this;
}

CComponentMesh::CComponentMesh(const CComponentMesh &other)
    : IComponentBase(other), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_9(other.m_unk_9), m_unk_A(other.m_unk_A), m_unk_B(other.m_unk_B), m_unk_C(other.m_unk_C), m_unk_10(other.m_unk_10)
{
}

TMaterial &TMaterial::operator=(const TMaterial &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
}

CGameObject::TMaterialPack &CGameObject::TMaterialPack::operator=(const TMaterialPack &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}
