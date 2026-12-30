#include "game/CTriLooseOctTree.h"
#include "game/CTriLooseOctTreeNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/triangle3d.h"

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
