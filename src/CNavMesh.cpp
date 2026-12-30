#include "game/CNavMesh.h"
#include "glitch/core/line3d.h"

void CNavMesh::SetVisible(bool)
{
}

#pragma clang optimize off

void CNavMesh::GetIndices(std::vector<unsigned short> &indices)
{
    short indexCount = static_cast<short>(m_unk_28 * 3);
    for (int index = 0; index < indexCount; ++index)
        indices.push_back(m_unk_34[index]);
}

void CNavMesh::GetVertices(std::vector<glitch::core::vector3df> &vertices)
{
    for (unsigned int index = 0; index < static_cast<unsigned int>(m_unk_2C); ++index)
        vertices.push_back(m_unk_30[index]);
}

#pragma clang optimize on

CNavMesh::~CNavMesh()
{
    if (m_unk_30) {
        delete[] m_unk_30;
        m_unk_30 = 0;
    }
    if (m_unk_34) {
        delete[] m_unk_34;
        m_unk_34 = 0;
    }
    if (m_unk_38) {
        delete[] m_unk_38;
        m_unk_38 = 0;
    }
    if (m_unk_3C) {
        delete[] m_unk_3C;
        m_unk_3C = 0;
    }
    if (m_unk_40) {
        for (unsigned int index = 0; index < static_cast<unsigned int>(m_unk_2C); ++index) {
            if (m_unk_40[index]) {
                delete[] m_unk_40[index];
                m_unk_40[index] = 0;
            }
        }
        delete[] m_unk_40;
        m_unk_40 = 0;
    }
    if (m_unk_48) {
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
}

bool CNavMesh::GetMovePath(const glitch::core::vector3df &from,
                           const glitch::core::vector3df &to,
                           std::vector<glitch::core::vector3df> &path,
                           bool adjust)
{
    glitch::core::vector3df start(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df end(0.0f, 0.0f, 0.0f);
    short startCell = static_cast<short>(GetCell(from, start, true));
    short endCell = static_cast<short>(GetCell(to, end, adjust));
    if (startCell < 0 || endCell < 0)
        return false;

    std::vector<glitch::core::line3df> restrictions;
    if (!GetPathRestrictions(startCell, endCell, restrictions))
        return false;

    path.push_back(start);
    ConstructPath(start, end, restrictions, 0, restrictions.size(), path);
    path.push_back(end);
    return true;
}

int CNavMesh::GetClosestPointOnMesh(const glitch::core::vector3df &point,
                                    glitch::core::vector3df &closest,
                                    short)
{
    return static_cast<short>(GetCell(point, closest, true));
}

glitch::core::vector3df CNavMesh::GetClosestPointOnMesh(const glitch::core::vector3df &point)
{
    glitch::core::vector3df closest(0.0f, 0.0f, 0.0f);
    GetCell(point, closest, true);
    return closest;
}

CNavMesh::CNavMesh()
{
    m_unk_0 = 0.0f;
    m_unk_4 = 0.0f;
    m_unk_8 = 0.0f;
    m_unk_C.X = 0.0f;
    m_unk_C.Y = 0.0f;
    m_unk_C.Z = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_1C = 1.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = -0.0f;
    m_unk_28 = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_48 = 0;
}

int CNavMesh::GetNextMoveNeighbor(short crtCell, short destCell)
{
    if (crtCell < 0 ||
        static_cast<unsigned int>(crtCell) >= static_cast<unsigned int>(m_unk_28) ||
        destCell < 0 ||
        static_cast<unsigned int>(destCell) >= static_cast<unsigned int>(m_unk_28)) {
        printf("assert %s failed(%d) %s\n",
               "crtCell >= 0 && crtCell < m_cellsCount && destCell >= 0 && destCell < m_cellsCount",
               0x198,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/PathFind/NavMesh.cpp");
    }

    int byteOffset = static_cast<int>(m_unk_44) * crtCell + (destCell >> 2);
    unsigned int packed = m_unk_48[byteOffset];
    return (packed >> ((destCell & 3) * 2)) & 3;
}
