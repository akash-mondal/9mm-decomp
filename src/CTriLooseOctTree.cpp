#include "game/CTriLooseOctTree.h"
#include "game/CTriLooseOctTreeNode.h"

__attribute__((optnone)) CTriLooseOctTree::CTriLooseOctTree()
{
    m_triLooseOctTreeNode = 0;
}

CTriLooseOctTree::~CTriLooseOctTree()
{
    if (m_triLooseOctTreeNode != 0) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = 0;
    }
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::line3df &line,
                                          std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(line, triangles);
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::aabbox3df &box,
                                          std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(box, triangles);
}

