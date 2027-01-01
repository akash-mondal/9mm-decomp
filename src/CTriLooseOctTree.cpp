#include "glitch/ps/PSConstants.h"
#include "game/CTriLooseOctTree.h"
#include "game/CTriLooseOctTreeNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/triangle3d.h"
#include <cfloat>
#include <cmath>

const unsigned char CTriLooseOctTreeNode::FLAGS_X_POZE = 0x55;
const unsigned char CTriLooseOctTreeNode::FLAGS_X_NEGE = 0xaa;
const unsigned char CTriLooseOctTreeNode::FLAGS_Y_POZE = 0x33;
const unsigned char CTriLooseOctTreeNode::FLAGS_Y_NEGE = 0xcc;
const unsigned char CTriLooseOctTreeNode::FLAGS_Z_POZE = 0x0f;
const unsigned char CTriLooseOctTreeNode::FLAGS_Z_NEGE = 0xf0;

static const int CHILD_COUNT = 8;

CTriLooseOctTreeNode::CTriLooseOctTreeNode(const glitch::core::aabbox3df &box, int level)
    : m_unk_0(level), m_unk_1C(0.0f, 0.0f, 0.0f)
{
    for (int i = CHILD_COUNT - 1; i >= 0; --i)
        m_unk_28[i] = NULL;

    const glitch::core::vector3df center = (box.MaxEdge + box.MinEdge) * 0.5f;
    const glitch::core::vector3df quarter = box.getExtent() * 0.25f;
    m_unk_4.MinEdge = center - quarter;
    m_unk_4.MaxEdge = center + quarter;
    m_unk_1C = quarter + box.getExtent() * 0.5f;
}

static inline unsigned char GetSides(float value, float lower, float upper, unsigned char positive, unsigned char negative)
{
    return (value > lower ? positive : 0) | (value < upper ? negative : 0);
}

inline unsigned char CTriLooseOctTreeNode::GetBoxFlags(const glitch::core::aabbox3df &box) const
{
    unsigned char flags = 0xff;
    if (box.MinEdge.X > m_unk_4.MaxEdge.X)
        flags &= FLAGS_X_POZE;
    else if (m_unk_4.MinEdge.X > box.MaxEdge.X)
        flags &= FLAGS_X_NEGE;
    if (box.MinEdge.Y > m_unk_4.MaxEdge.Y)
        flags &= FLAGS_Y_POZE;
    else if (m_unk_4.MinEdge.Y > box.MaxEdge.Y)
        flags &= FLAGS_Y_NEGE;
    if (box.MinEdge.Z > m_unk_4.MaxEdge.Z)
        flags &= FLAGS_Z_POZE;
    else if (m_unk_4.MinEdge.Z > box.MaxEdge.Z)
        flags &= FLAGS_Z_NEGE;
    return flags;
}

unsigned char CTriLooseOctTreeNode::GetLineIntersFlags(const glitch::core::line3df &line) const
{
    unsigned char hits = 0;

    if (line.end.X != line.start.X) {
        const float inverse = 1.0f / (line.end.X - line.start.X);
        float t = (m_unk_4.MinEdge.X - line.start.X) * inverse;
        float y = t * (line.end.Y - line.start.Y) + line.start.Y;
        float z = t * (line.end.Z - line.start.Z) + line.start.Z;
        hits |= FLAGS_X_POZE & GetSides(y, m_unk_4.MinEdge.Y, m_unk_4.MaxEdge.Y, FLAGS_Y_POZE, FLAGS_Y_NEGE) & GetSides(z, m_unk_4.MinEdge.Z, m_unk_4.MaxEdge.Z, FLAGS_Z_POZE, FLAGS_Z_NEGE);
        t = (m_unk_4.MaxEdge.X - line.start.X) * inverse;
        y = t * (line.end.Y - line.start.Y) + line.start.Y;
        z = t * (line.end.Z - line.start.Z) + line.start.Z;
        hits |= FLAGS_X_NEGE & GetSides(y, m_unk_4.MinEdge.Y, m_unk_4.MaxEdge.Y, FLAGS_Y_POZE, FLAGS_Y_NEGE) & GetSides(z, m_unk_4.MinEdge.Z, m_unk_4.MaxEdge.Z, FLAGS_Z_POZE, FLAGS_Z_NEGE);
    }

    if (line.start.Y != line.end.Y) {
        const float inverse = 1.0f / (line.end.Y - line.start.Y);
        float t = (m_unk_4.MinEdge.Y - line.start.Y) * inverse;
        float x = t * (line.end.X - line.start.X) + line.start.X;
        float z = t * (line.end.Z - line.start.Z) + line.start.Z;
        hits |= FLAGS_Y_POZE & GetSides(x, m_unk_4.MinEdge.X, m_unk_4.MaxEdge.X, FLAGS_X_POZE, FLAGS_X_NEGE) & GetSides(z, m_unk_4.MinEdge.Z, m_unk_4.MaxEdge.Z, FLAGS_Z_POZE, FLAGS_Z_NEGE);
        t = (m_unk_4.MaxEdge.Y - line.start.Y) * inverse;
        x = t * (line.end.X - line.start.X) + line.start.X;
        z = t * (line.end.Z - line.start.Z) + line.start.Z;
        hits |= FLAGS_Y_NEGE & GetSides(x, m_unk_4.MinEdge.X, m_unk_4.MaxEdge.X, FLAGS_X_POZE, FLAGS_X_NEGE) & GetSides(z, m_unk_4.MinEdge.Z, m_unk_4.MaxEdge.Z, FLAGS_Z_POZE, FLAGS_Z_NEGE);
    }

    if (line.start.Z != line.end.Z) {
        const float inverse = 1.0f / (line.end.Z - line.start.Z);
        float t = (m_unk_4.MinEdge.Z - line.start.Z) * inverse;
        float x = t * (line.end.X - line.start.X) + line.start.X;
        float y = t * (line.end.Y - line.start.Y) + line.start.Y;
        hits |= FLAGS_Z_POZE & GetSides(x, m_unk_4.MinEdge.X, m_unk_4.MaxEdge.X, FLAGS_X_POZE, FLAGS_X_NEGE) & GetSides(y, m_unk_4.MinEdge.Y, m_unk_4.MaxEdge.Y, FLAGS_Y_POZE, FLAGS_Y_NEGE);
        t = (m_unk_4.MaxEdge.Z - line.start.Z) * inverse;
        x = t * (line.end.X - line.start.X) + line.start.X;
        y = t * (line.end.Y - line.start.Y) + line.start.Y;
        hits |= FLAGS_Z_NEGE & GetSides(x, m_unk_4.MinEdge.X, m_unk_4.MaxEdge.X, FLAGS_X_POZE, FLAGS_X_NEGE) & GetSides(y, m_unk_4.MinEdge.Y, m_unk_4.MaxEdge.Y, FLAGS_Y_POZE, FLAGS_Y_NEGE);
    }

    glitch::core::aabbox3df box(line.start);
    box.addInternalPoint(line.end);
    const unsigned char flags = GetBoxFlags(box);
    return hits & flags;
}

CTriLooseOctTree::CTriLooseOctTree()
{
    m_triLooseOctTreeNode = NULL;
}

CTriLooseOctTreeNode::~CTriLooseOctTreeNode()
{
    for (int i = CHILD_COUNT - 1; i >= 0; --i) {
        if (m_unk_28[i]) {
            delete m_unk_28[i];
            m_unk_28[i] = NULL;
        }
    }
    m_unk_48.clear();
}

CTriLooseOctTree::~CTriLooseOctTree()
{
    if (m_triLooseOctTreeNode) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = NULL;
    }
}

void CTriLooseOctTreeNode::GetIntersTriangles(const glitch::core::line3df &line, std::vector<int> &triangles) const
{
    const unsigned char flags = GetLineIntersFlags(line);

    for (int i = CHILD_COUNT - 1; i >= 0; --i) {
        if ((flags & (1 << i)) && m_unk_28[i])
            m_unk_28[i]->GetIntersTriangles(line, triangles);
    }

    for (std::vector<std::pair<int, unsigned char> >::const_iterator it = m_unk_48.begin(); it != m_unk_48.end(); ++it) {
        if (it->second & flags)
            triangles.push_back(it->first);
    }
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::line3df &line, std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(line, triangles);
}

void CTriLooseOctTreeNode::GetIntersTriangles(const glitch::core::aabbox3df &box, std::vector<int> &triangles) const
{
    const unsigned char flags = GetBoxFlags(box);

    for (int i = CHILD_COUNT - 1; i >= 0; --i) {
        if ((flags & (1 << i)) && m_unk_28[i])
            m_unk_28[i]->GetIntersTriangles(box, triangles);
    }

    for (std::vector<std::pair<int, unsigned char> >::const_iterator it = m_unk_48.begin(); it != m_unk_48.end(); ++it) {
        if (it->second & flags)
            triangles.push_back(it->first);
    }
}

void CTriLooseOctTree::GetIntersTriangles(const glitch::core::aabbox3df &box, std::vector<int> &triangles) const
{
    m_triLooseOctTreeNode->GetIntersTriangles(box, triangles);
}

void CTriLooseOctTreeNode::AddTriangle(const glitch::core::triangle3df &triangle, const glitch::core::aabbox3df &box, int index)
{
    unsigned char flags = 0xff;
    if (box.MinEdge.X > m_unk_4.MinEdge.X)
        flags &= FLAGS_X_POZE;
    else if (m_unk_4.MaxEdge.X > box.MaxEdge.X)
        flags &= FLAGS_X_NEGE;
    if (box.MinEdge.Y > m_unk_4.MinEdge.Y)
        flags &= FLAGS_Y_POZE;
    else if (m_unk_4.MaxEdge.Y > box.MaxEdge.Y)
        flags &= FLAGS_Y_NEGE;
    if (box.MinEdge.Z > m_unk_4.MinEdge.Z)
        flags &= FLAGS_Z_POZE;
    else if (m_unk_4.MaxEdge.Z > box.MaxEdge.Z)
        flags &= FLAGS_Z_NEGE;

    const glitch::core::plane3df plane(triangle.pointA, triangle.pointB, triangle.pointC);
    for (int i = CHILD_COUNT - 1; i >= 0; --i) {
        const int flag = 1 << i;
        if (flag & flags) {
            glitch::core::vector3df nearPoint(box.MaxEdge);
            glitch::core::vector3df farPoint(box.MinEdge);
            if (plane.Normal.X > 0.0f)
                std::swap(nearPoint.X, farPoint.X);
            if (plane.Normal.Y > 0.0f)
                std::swap(nearPoint.Y, farPoint.Y);
            if (plane.Normal.Z > 0.0f)
                std::swap(nearPoint.Z, farPoint.Z);
            if (plane.getDistanceTo(nearPoint) > 0.0f || plane.getDistanceTo(farPoint) < 0.0f)
                flags &= ~flag;
        }
    }

    switch (flags) {
    case 0x01:
        AddTriToChild(0, triangle, box, index);
        break;
    case 0x02:
        AddTriToChild(1, triangle, box, index);
        break;
    case 0x04:
        AddTriToChild(2, triangle, box, index);
        break;
    case 0x08:
        AddTriToChild(3, triangle, box, index);
        break;
    case 0x10:
        AddTriToChild(4, triangle, box, index);
        break;
    case 0x20:
        AddTriToChild(5, triangle, box, index);
        break;
    case 0x40:
        AddTriToChild(6, triangle, box, index);
        break;
    case 0x80:
        AddTriToChild(7, triangle, box, index);
        break;
    default:
        m_unk_48.push_back(std::pair<int, unsigned char>(index, flags));
        break;
    }
}

void CTriLooseOctTreeNode::AddTriToChild(unsigned char child, const glitch::core::triangle3df &triangle, const glitch::core::aabbox3df &box, int index)
{
    if (m_unk_0 > 0) {
        if (!m_unk_28[child]) {
            glitch::core::aabbox3df childBox(m_unk_4);
            const unsigned char flag = 1 << child;
            childBox.addInternalPoint(glitch::core::vector3df(
                (flag & FLAGS_X_POZE) ? m_unk_4.MinEdge.X + m_unk_1C.X : m_unk_4.MaxEdge.X - m_unk_1C.X,
                (flag & FLAGS_Y_POZE) ? m_unk_4.MinEdge.Y + m_unk_1C.Y : m_unk_4.MaxEdge.Y - m_unk_1C.Y,
                (flag & FLAGS_Z_POZE) ? m_unk_4.MinEdge.Z + m_unk_1C.Z : m_unk_4.MaxEdge.Z - m_unk_1C.Z));
            m_unk_28[child] = new CTriLooseOctTreeNode(childBox, m_unk_0 - 1);
        }
        m_unk_28[child]->AddTriangle(triangle, box, index);
    } else {
        m_unk_48.push_back(std::pair<int, unsigned char>(index, 1 << child));
    }
}

void CTriLooseOctTree::SetTriangles(const std::vector<glitch::core::triangle3df> &triangles)
{
    glitch::core::aabbox3df box;
    box.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    box.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
    for (std::vector<glitch::core::triangle3df>::const_iterator it = triangles.begin(); it != triangles.end(); ++it) {
        box.addInternalPoint(it->pointA);
        box.addInternalPoint(it->pointB);
        box.addInternalPoint(it->pointC);
    }

    // the root is a cube, its smallest nodes have a size of about 32
    const float sizeX = box.MaxEdge.X - box.MinEdge.X;
    const float sizeY = box.MaxEdge.Y - box.MinEdge.Y;
    const float sizeZ = box.MaxEdge.Z - box.MinEdge.Z;
    const float sizeYZ = sizeY > sizeZ ? sizeY : sizeZ;
    const float size = sizeX > sizeYZ ? sizeX : sizeYZ;
    box.MaxEdge = box.MinEdge + glitch::core::vector3df(size, size, size);
    const double logSize = log(size * 0.03125f);
    const double logTwo = log(2.0);

    if (m_triLooseOctTreeNode) {
        delete m_triLooseOctTreeNode;
        m_triLooseOctTreeNode = NULL;
    }
    m_triLooseOctTreeNode = new CTriLooseOctTreeNode(box, static_cast<int>(logSize / logTwo));

    for (int i = triangles.size() - 1; i >= 0; --i) {
        const glitch::core::triangle3df &triangle = triangles[i];
        glitch::core::aabbox3df triangleBox(triangle.pointA);
        triangleBox.addInternalPoint(triangle.pointB);
        triangleBox.addInternalPoint(triangle.pointC);
        m_triLooseOctTreeNode->AddTriangle(triangle, triangleBox, i);
    }
}
