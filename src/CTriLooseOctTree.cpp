#include "glitch/ps/PSConstants.h"
#include "game/CTriLooseOctTree.h"
#include "game/CTriLooseOctTreeNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/line3d.h"

namespace {

inline void addPoint(glitch::core::aabbox3df &box, const glitch::core::vector3df &point)
{
    box.MaxEdge.X = std::max(box.MaxEdge.X, point.X);
    box.MaxEdge.Y = std::max(box.MaxEdge.Y, point.Y);
    box.MaxEdge.Z = std::max(box.MaxEdge.Z, point.Z);
    box.MinEdge.X = std::min(box.MinEdge.X, point.X);
    box.MinEdge.Y = std::min(box.MinEdge.Y, point.Y);
    box.MinEdge.Z = std::min(box.MinEdge.Z, point.Z);
}

}

void CTriLooseOctTree::SetTriangles(const std::vector<glitch::core::triangle3df> &triangles)
{
    glitch::core::aabbox3df box;
    box.MinEdge = glitch::core::vector3df(3.4028235e+38f, 3.4028235e+38f, 3.4028235e+38f);
    box.MaxEdge = glitch::core::vector3df(-3.4028235e+38f, -3.4028235e+38f, -3.4028235e+38f);

    for (std::vector<glitch::core::triangle3df>::const_iterator it = triangles.begin();
         it != triangles.end(); ++it) {
        addPoint(box, it->pointA);
        addPoint(box, it->pointB);
        addPoint(box, it->pointC);
    }

    const float spanX = box.MaxEdge.X - box.MinEdge.X;
    const float spanY = box.MaxEdge.Y - box.MinEdge.Y;
    const float spanZ = box.MaxEdge.Z - box.MinEdge.Z;
    const float maxSpanYZ = spanY > spanZ ? spanY : spanZ;
    const float maxSpan = spanX > maxSpanYZ ? spanX : maxSpanYZ;

    box.MaxEdge.X = maxSpan + box.MinEdge.X;
    box.MaxEdge.Y = maxSpan + box.MinEdge.Y;
    box.MaxEdge.Z = maxSpan + box.MinEdge.Z;

    const double logSize = log(maxSpan * 0.03125f);
    const double logTwo = log(2.0);
    const int level = static_cast<int>(logSize / logTwo);

    if (m_triLooseOctTreeNode != 0) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = 0;
    }

    m_triLooseOctTreeNode = new CTriLooseOctTreeNode(box, level);

    for (int i = static_cast<int>(triangles.size()) - 1; i >= 0; --i) {
        const glitch::core::triangle3df &triangle = triangles[i];
        glitch::core::aabbox3df triangleBox;
        triangleBox.MinEdge = triangle.pointA;
        triangleBox.MaxEdge = triangle.pointA;
        addPoint(triangleBox, triangle.pointB);
        addPoint(triangleBox, triangle.pointC);
        m_triLooseOctTreeNode->AddTriangle(triangle, triangleBox, i);
    }
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::line3df &line,
                                          std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(line, triangles);
}

void CTriLooseOctTreeNode::GetIntersTriangles(const glitch::core::line3df &line,
                                              std::vector<int> &triangles) const
{
    const unsigned char flags = GetLineIntersFlags(line);

    if ((flags & 0x80) != 0 && m_triLooseOctTreeNode != 0)
        m_triLooseOctTreeNode->GetIntersTriangles(line, triangles);

    for (int i = 6; i >= 0; --i) {
        if ((flags & (1 << i)) != 0 && m_unk_28[i] != 0)
            m_unk_28[i]->GetIntersTriangles(line, triangles);
    }

    for (std::vector<std::pair<int, unsigned char> >::const_iterator it = m_unk_48.begin();
         it != m_unk_48.end(); ++it) {
        if ((it->second & flags) != 0)
            triangles.push_back(it->first);
    }
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::aabbox3df &box,
                                          std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(box, triangles);
}

void CTriLooseOctTreeNode::GetIntersTriangles(const glitch::core::aabbox3df &box,
                                              std::vector<int> &triangles) const
{
    unsigned char flags = 0x55;
    if (box.MinEdge.X <= m_unk_10) {
        if (m_unk_4 <= box.MaxEdge.X)
            flags = 0xff;
        else
            flags = 0xaa;
    }

    if (box.MinEdge.Y > m_unk_14)
        flags &= 0x33;
    else if (m_unk_8 > box.MaxEdge.Y)
        flags &= 0xcc;

    if (box.MinEdge.Z > m_unk_18)
        flags &= 0x0f;
    else if (m_unk_C > box.MaxEdge.Z)
        flags &= 0xf0;

    if ((flags & 0x80) != 0 && m_triLooseOctTreeNode != 0)
        m_triLooseOctTreeNode->GetIntersTriangles(box, triangles);

    for (int i = 6; i >= 0; --i) {
        if ((flags & (1 << i)) != 0 && m_unk_28[i] != 0)
            m_unk_28[i]->GetIntersTriangles(box, triangles);
    }

    for (std::vector<std::pair<int, unsigned char> >::const_iterator it = m_unk_48.begin();
         it != m_unk_48.end(); ++it) {
        if ((it->second & flags) != 0)
            triangles.push_back(it->first);
    }
}

CTriLooseOctTree::~CTriLooseOctTree()
{
    if (m_triLooseOctTreeNode != 0) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = 0;
    }
}

CTriLooseOctTreeNode::~CTriLooseOctTreeNode()
{
    if (m_triLooseOctTreeNode != 0) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = 0;
    }
    for (int i = 6; i >= 0; --i) {
        if (m_unk_28[i] != 0) {
            delete m_unk_28[i];
            m_unk_28[i] = 0;
        }
    }
    m_unk_48.clear();
}

CTriLooseOctTree::CTriLooseOctTree()
{
    m_triLooseOctTreeNode = 0;
}

unsigned char CTriLooseOctTreeNode::GetLineIntersFlags(const glitch::core::line3df &line) const
{
    const float start[] = {line.start.X, line.start.Y, line.start.Z};
    const float end[] = {line.end.X, line.end.Y, line.end.Z};
    const float lower[] = {m_unk_4, m_unk_8, m_unk_C};
    const float upper[] = {m_unk_10, m_unk_14, m_unk_18};
    const unsigned char lowerMasks[] = {0x55, 0x33, 0x0f};
    const unsigned char upperMasks[] = {0xaa, 0xcc, 0xf0};
    unsigned char intersections = 0;
    for (int axis = 0; axis < 3; ++axis) {
        if (end[axis] == start[axis])
            continue;
        float inverseDelta = 1.0f / (end[axis] - start[axis]);
        for (int side = 0; side < 2; ++side) {
            float boundary = side == 0 ? lower[axis] : upper[axis];
            float fraction = (boundary - start[axis]) * inverseDelta;
            unsigned char flags = side == 0 ? lowerMasks[axis] : upperMasks[axis];
            for (int other = 0; other < 3; ++other) {
                if (other == axis)
                    continue;
                float coordinate = fraction * (end[other] - start[other]) + start[other];
                unsigned char sides = 0;
                if (lower[other] < coordinate)
                    sides |= lowerMasks[other];
                if (coordinate < upper[other])
                    sides |= upperMasks[other];
                flags &= sides;
            }
            intersections |= flags;
        }
    }
    unsigned char segmentMask = 0xff;
    for (int axis = 0; axis < 3; ++axis) {
        float minimum = end[axis] < start[axis] ? end[axis] : start[axis];
        float maximum = start[axis] < end[axis] ? end[axis] : start[axis];
        if (upper[axis] < minimum)
            segmentMask &= lowerMasks[axis];
        else if (maximum < lower[axis])
            segmentMask &= upperMasks[axis];
    }
    return intersections & segmentMask;
}

CTriLooseOctTreeNode::CTriLooseOctTreeNode(const glitch::core::aabbox3df &box, int value)
    : m_unk_0(value),
      m_unk_4(-1.0f),
      m_unk_8(-1.0f),
      m_unk_C(-1.0f),
      m_unk_10(1.0f),
      m_unk_14(1.0f),
      m_unk_18(1.0f),
      m_unk_1C(0.0f),
      m_unk_20(0.0f),
      m_unk_24(0.0f)
{
    m_triLooseOctTreeNode = 0;
    for (int i = 6; i >= 0; --i)
        m_unk_28[i] = 0;

    const float centerX = (box.MinEdge.X + box.MaxEdge.X) * 0.5f;
    const float centerY = (box.MinEdge.Y + box.MaxEdge.Y) * 0.5f;
    const float centerZ = (box.MinEdge.Z + box.MaxEdge.Z) * 0.5f;
    const float quarterX = (box.MaxEdge.X - box.MinEdge.X) * 0.25f;
    const float quarterY = (box.MaxEdge.Y - box.MinEdge.Y) * 0.25f;
    const float quarterZ = (box.MaxEdge.Z - box.MinEdge.Z) * 0.25f;

    m_unk_4 = centerX - quarterX;
    m_unk_8 = centerY - quarterY;
    m_unk_C = centerZ - quarterZ;
    m_unk_10 = centerX + quarterX;
    m_unk_14 = centerY + quarterY;
    m_unk_18 = centerZ + quarterZ;

    m_unk_1C = quarterX + (box.MaxEdge.X - box.MinEdge.X) * 0.5f;
    m_unk_20 = quarterY + (box.MaxEdge.Y - box.MinEdge.Y) * 0.5f;
    m_unk_24 = quarterZ + (box.MaxEdge.Z - box.MinEdge.Z) * 0.5f;
}
