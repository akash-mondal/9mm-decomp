#include "game/CTriLooseOctTreeNode.h"
#include "glitch/core/aabbox3d.h"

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
