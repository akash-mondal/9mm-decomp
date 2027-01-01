#include "glitch/ps/PSConstants.h"
#include "game/CNavMesh.h"
#include "glitch/core/line3d.h"
#include "game/CTemplateNavMesh.h"
#include "game/CMemoryStream.h"
#include "glitch/core/plane3d.h"
#include <algorithm>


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
        for (unsigned int index = 0; index < static_cast<unsigned int>(m_unk_2C); index++) {
            if (!m_unk_40[index])
                continue;
            delete[] m_unk_40[index];
            m_unk_40[index] = 0;
        }
        if (m_unk_40) {
            delete[] m_unk_40;
            m_unk_40 = 0;
        }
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

    int shift = (destCell & 3) * 2;
    int direction = m_unk_48[m_unk_44 * crtCell + (destCell >> 2)];
    return (direction >> shift) & 3;
}

CNavMesh::CNavMesh()
{
    m_unk_0.X = 0.0f;
    m_unk_0.Y = 0.0f;
    m_unk_0.Z = 0.0f;
    m_unk_C.X = 0.0f;
    m_unk_C.Y = 0.0f;
    m_unk_C.Z = 0.0f;
    m_unk_18.X = 0.0f;
    m_unk_18.Y = 1.0f;
    m_unk_18.Z = 0.0f;
    m_unk_24 = -m_unk_0.X;
    m_unk_28 = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_48 = 0;
}


extern float g_00475ffc;

void CNavMesh::Create(CMemoryStream *stream)
{
    if (m_unk_28)
        printf("assert %s failed(%d) %s\n", "m_cellsCount == 0", 0x42,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/PathFind/NavMesh.cpp");

    CTemplateNavMesh component;
    component.Load(stream);

    m_unk_28 = static_cast<short>(stream->ReadShort());
    m_unk_2C = static_cast<short>(stream->ReadShort());
    stream->Read(m_unk_0);

    glitch::core::vector3df normal(0.0f, 0.0f, 0.0f);
    stream->Read(normal);

    m_unk_18 = m_unk_0;
    m_unk_24 = -(normal.X * m_unk_18.X + normal.Y * m_unk_18.Y + normal.Z * m_unk_18.Z);
    stream->Read(m_unk_C);

    m_unk_30 = new glitch::core::vector3df[m_unk_2C];
    for (unsigned int vertex = 0; vertex < static_cast<unsigned int>(m_unk_2C); ++vertex)
        stream->Read(m_unk_30[vertex]);

    m_unk_40 = new short *[m_unk_2C];
    m_unk_3C = new short[m_unk_2C];
    for (unsigned int cell = 0; cell < static_cast<unsigned int>(m_unk_2C); ++cell) {
        unsigned short neighborCount = static_cast<unsigned short>(stream->ReadShort());
        m_unk_3C[cell] = static_cast<short>(neighborCount);
        if (!neighborCount)
            printf("assert %s failed(%d) %s\n", "neighCnt > 0", 0x61,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/PathFind/NavMesh.cpp");

        short *neighbors = new short[neighborCount];
        m_unk_40[cell] = neighbors;
        for (unsigned int neighbor = 0; neighbor < neighborCount; ++neighbor)
            neighbors[neighbor] = static_cast<short>(stream->ReadShort());
    }

    short indexCount = static_cast<short>(m_unk_28 * 3);
    m_unk_34 = new unsigned short[indexCount];
    for (int index = 0; index < indexCount; ++index)
        m_unk_34[index] = static_cast<unsigned short>(stream->ReadShort());

    m_unk_38 = new short[indexCount];
    for (int index = 0; index < indexCount; ++index)
        m_unk_38[index] = static_cast<short>(stream->ReadShort());

    m_unk_44 = static_cast<unsigned short>(static_cast<unsigned int>(m_unk_28 + 3) >> 2);
    m_unk_48 = new unsigned char[m_unk_44 * m_unk_28];
    for (unsigned int cell = 0; cell < static_cast<unsigned int>(m_unk_28); ++cell)
        stream->ReadData(&m_unk_48[m_unk_44 * cell], m_unk_44);
}

int CNavMesh::GetCell(const glitch::core::vector3df &point,
                      glitch::core::vector3df &closest,
                      bool useClosestPoint)
{
    float bestDistance = g_00475ffc;
    short bestCell = -1;

    if (useClosestPoint) {
        for (int cell = m_unk_28 - 1; cell >= 0; --cell) {
            unsigned short base = cell * 3;
            const glitch::core::vector3df &v0 = m_unk_30[m_unk_34[base]];
            const glitch::core::vector3df &v1 = m_unk_30[m_unk_34[base + 1]];
            const glitch::core::vector3df &v2 = m_unk_30[m_unk_34[base + 2]];
            glitch::core::vector3df candidate(0.0f, 0.0f, 0.0f);

            if (!isOnSameSide(point, v0, v1, v2)) {
                candidate = glitch::core::line3df(v1, v2).getClosestPoint(point);
            } else if (!isOnSameSide(point, v1, v2, v0)) {
                candidate = glitch::core::line3df(v2, v0).getClosestPoint(point);
            } else if (!isOnSameSide(point, v2, v0, v1)) {
                candidate = glitch::core::line3df(v0, v1).getClosestPoint(point);
            } else {
                glitch::core::plane3df plane(v0, v1, v2);
                plane.getIntersectionWithLine(point, m_unk_0, candidate);
            }

            float deltaX = candidate.X - point.X;
            float deltaY = candidate.Y - point.Y;
            float deltaZ = candidate.Z - point.Z;
            float distance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
            if (distance < bestDistance) {
                bestCell = static_cast<short>(cell);
                closest = candidate;
                bestDistance = distance;
            }
        }
    } else {
        for (int cell = m_unk_28 - 1; cell >= 0; --cell) {
            unsigned short base = cell * 3;
            const glitch::core::vector3df &v0 = m_unk_30[m_unk_34[base]];
            const glitch::core::vector3df &v1 = m_unk_30[m_unk_34[base + 1]];
            const glitch::core::vector3df &v2 = m_unk_30[m_unk_34[base + 2]];
            glitch::core::plane3df plane(v0, v1, v2);

            float distance = __builtin_fabsf(point.X * plane.Normal.X + point.Y * plane.Normal.Y
                                             + point.Z * plane.Normal.Z + plane.D);
            if (distance < bestDistance
                && isOnSameSide(point, v0, v1, v2)
                && isOnSameSide(point, v1, v2, v0)
                && isOnSameSide(point, v2, v0, v1)) {
                bestCell = static_cast<short>(cell);
                plane.getIntersectionWithLine(point, m_unk_0, closest);
                bestDistance = distance;
            }
        }
    }

    return bestCell;
}

void CNavMesh::ConstructPath(const glitch::core::vector3df &start,
                             const glitch::core::vector3df &end,
                             const std::vector<glitch::core::line3df> &restrictions,
                             unsigned int first,
                             unsigned int last,
                             std::vector<glitch::core::vector3df> &path)
{
    if (first >= last)
        return;

    glitch::core::vector3df offset(start.X + m_unk_0.X, start.Y + m_unk_0.Y, start.Z + m_unk_0.Z);
    glitch::core::plane3df plane(start, end, offset);

    glitch::core::vector3df bestPoint(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df candidate(0.0f, 0.0f, 0.0f);
    int bestIndex = -1;
    float bestDistance = 0.0f;

    for (unsigned int index = first; index != last; ++index) {
        const glitch::core::line3df &line = restrictions[index];
        glitch::core::vector3df direction(line.start.X - line.end.X,
                                          line.start.Y - line.end.Y,
                                          line.start.Z - line.end.Z);
        candidate = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

        if (plane.getIntersectionWithLine(line.start, direction, candidate)) {
            float segmentZ = line.start.Z - line.end.Z;
            float segmentY = line.start.Y - line.end.Y;
            float segmentX = line.start.X - line.end.X;
            float segmentDistance = segmentX * segmentX + segmentY * segmentY + segmentZ * segmentZ;
            float startDistance = (candidate.X - line.start.X) * (candidate.X - line.start.X)
                                + (candidate.Y - line.start.Y) * (candidate.Y - line.start.Y)
                                + (candidate.Z - line.start.Z) * (candidate.Z - line.start.Z);
            float endDistance = (candidate.X - line.end.X) * (candidate.X - line.end.X)
                              + (candidate.Y - line.end.Y) * (candidate.Y - line.end.Y)
                              + (candidate.Z - line.end.Z) * (candidate.Z - line.end.Z);

            if (startDistance > endDistance && startDistance > segmentDistance) {
                candidate = line.end;
                float distance = __builtin_fabsf(line.end.X * plane.Normal.X
                                                 + line.end.Y * plane.Normal.Y
                                                 + line.end.Z * plane.Normal.Z + plane.D);
                if (distance > bestDistance) {
                    bestPoint = candidate;
                    bestIndex = static_cast<int>(index);
                    bestDistance = distance;
                }
            } else if (endDistance > startDistance && endDistance > segmentDistance) {
                candidate = line.start;
                float distance = __builtin_fabsf(line.start.X * plane.Normal.X
                                                 + line.start.Y * plane.Normal.Y
                                                 + line.start.Z * plane.Normal.Z + plane.D);
                if (distance > bestDistance) {
                    bestPoint = candidate;
                    bestIndex = static_cast<int>(index);
                    bestDistance = distance;
                }
            }
        } else {
            candidate = glitch::core::vector3df(0.5f * (line.start.X + line.end.X),
                                                0.5f * (line.start.Y + line.end.Y),
                                                0.5f * (line.start.Z + line.end.Z));
            float distance = __builtin_fabsf(candidate.X * plane.Normal.X
                                             + candidate.Y * plane.Normal.Y
                                             + candidate.Z * plane.Normal.Z + plane.D);
            if (distance > bestDistance) {
                bestPoint = candidate;
                bestIndex = static_cast<int>(index);
                bestDistance = distance;
            }
        }
    }

    if (bestIndex >= 0) {
        ConstructPath(start, bestPoint, restrictions, first, static_cast<unsigned int>(bestIndex), path);
        path.push_back(bestPoint);
        ConstructPath(bestPoint, end, restrictions, static_cast<unsigned int>(bestIndex + 1), last, path);
        return;
    }

    for (int index = first; index != last; ++index) {
        const glitch::core::line3df &line = restrictions[index];
        glitch::core::vector3df direction(line.start.X - line.end.X,
                                          line.start.Y - line.end.Y,
                                          line.start.Z - line.end.Z);
        glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
        if (plane.getIntersectionWithLine(line.start, direction, intersection))
            path.push_back(intersection);
    }
}

bool CNavMesh::GetPathRestrictions(short startCell, short endCell, std::vector<glitch::core::line3df> &restrictions)
{
    std::vector<short> visited;
    visited.push_back(startCell);
    while (startCell != endCell) {
        unsigned short base = startCell * 3;
        int endInt = endCell;
        unsigned char dir = GetNextMoveNeighbor(startCell, endInt);
        glitch::core::line3df edge;
        glitch::core::vector3df p, q;
        switch (dir) {
        case 0:
            p = m_unk_30[m_unk_34[base + 1]];
            q = m_unk_30[m_unk_34[base + 2]];
            break;
        case 1:
            p = m_unk_30[m_unk_34[base]];
            q = m_unk_30[m_unk_34[base + 2]];
            break;
        case 2:
            p = m_unk_30[m_unk_34[base]];
            q = m_unk_30[m_unk_34[base + 1]];
            break;
        case 3:
            return false;
        }
        edge = glitch::core::line3df(p, q);
        restrictions.push_back(edge);
        startCell = m_unk_38[startCell * 3 + dir];
        if (std::find(visited.begin(), visited.end(), startCell) != visited.end())
            return false;
        visited.push_back(startCell);
    }
    return true;
}

bool CNavMesh::isOnSameSide(const glitch::core::vector3df &p1, const glitch::core::vector3df &p2, const glitch::core::vector3df &a, const glitch::core::vector3df &b) const
{
    const glitch::core::plane3df plane(a, b, a + m_unk_0);
    const float d1 = plane.Normal.dotProduct(p1) + plane.D;
    const float d2 = plane.Normal.dotProduct(p2) + plane.D;
    return (d1 >= 0.0f && d2 >= 0.0f) || (d1 <= 0.0f && d2 <= 0.0f);
}
