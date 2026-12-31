#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace core {
}
float distanceKdTree(const std::pair<unsigned int, glitch::core::aabbox3df> &, const std::pair<unsigned int, glitch::core::aabbox3df> &); // 0x3a96d5
float distanceKdTree(const std::pair<unsigned int, glitch::core::aabbox3df> &, const glitch::core::aabbox3df &); // 0x3a9767

namespace core {
inline float getComponent(const glitch::core::vector3df &position, char axis) { return (&position.X)[static_cast<int>(axis)]; }
inline float getCenter(const glitch::core::aabbox3df &box, char axis) { return getComponent(box.getCenter(), axis); }
// true when the middle of the element lies on the lower side of the plane
inline bool isLowerThanPlane(const std::pair<unsigned int, glitch::core::aabbox3df> &element, char axis, float plane)
{
    return getCenter(element.second, axis) < plane;
}
inline float getSquaredPlaneDistance(const std::pair<unsigned int, glitch::core::aabbox3df> &element, char axis, float plane)
{
    const float distance = getCenter(element.second, axis) - plane;
    return distance * distance;
}
// size about 0x54 (never allocated alone), from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >
template<typename T0> struct CKdTree {
    typedef std::vector<T0, glitch::core::SAllocator<T0> > ElementVector;
    struct SEqPredicate {
        explicit SEqPredicate(const T0 &element) : m_element(element) {}
        bool operator()(const T0 &other) const { return m_element == other; }

        const T0 &m_element;
    };
    // size 0x8, from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >::SKdDistance
    struct SKdDistance {
        bool operator<(const SKdDistance &other) const { return m_distance < other.m_distance; }

        float m_distance; // +0x0
        const T0 *m_element; // +0x4
    };
    typedef std::priority_queue<SKdDistance, std::vector<SKdDistance>, std::less<SKdDistance> > DistanceQueue;
    // size 0x1C, from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >::SKdNode
    struct SKdNode {
        SKdNode() : m_lower(0), m_upper(0) {}

        ElementVector m_elements; // +0x0
        float m_plane; // +0xC
        SKdNode *m_lower; // +0x10
        SKdNode *m_upper; // +0x14
        char m_axis; // +0x18
    };
    HEADER_IMPLICIT(HEADER_INLINE ~CKdTree();) // 0x3ac818
    HEADER_INLINE CKdTree(const glitch::core::aabbox3df &, unsigned int); // 0x3acc40
    HEADER_INLINE void findFarthestElemInternal(const T0 *&, float &, const SKdNode *) const; // 0x3acce4
    HEADER_INLINE void findKNearestElemsInternal(unsigned int &, const T0 &, DistanceQueue &, const SKdNode *, float &) const; // 0x3acdc0
    HEADER_INLINE void findKNearest(unsigned int, const T0 &, ElementVector &) const; // 0x3acfd4
    HEADER_INLINE void removeElemInternal(const T0 &, SKdNode *); // 0x3ad080
    HEADER_INLINE void addElemInternal(const T0 &, SKdNode *, unsigned int, const glitch::core::aabbox3df &); // 0x3ad152
    void addElem(const T0 &element) // only inlined in the original
    {
        addElemInternal(element, &m_root, m_depth, m_boundingBox);
        ++m_count;
    }
    void removeElem(const T0 &element) { removeElemInternal(element, &m_root); } // only inlined in the original
    const T0 &findFarthestElem() const // only inlined in the original
    {
        float distance = -1.0f;
        const T0 *farthest = 0;
        findFarthestElemInternal(farthest, distance, &m_root);
        return *farthest;
    }

    SKdNode m_root; // +0x0
    boost::object_pool<SKdNode, boost::default_user_allocator_new_delete> m_nodePool; // +0x1C
    unsigned int m_depth; // +0x34
    glitch::core::aabbox3df m_boundingBox; // +0x38
    int m_count; // +0x50
};

template<typename T0> CKdTree<T0>::CKdTree(const glitch::core::aabbox3df &boundingBox, unsigned int depth)
    : m_depth(depth), m_boundingBox(boundingBox), m_count(0)
{
    m_root.m_plane = getCenter(boundingBox, 0);
    m_root.m_axis = 0;
}

template<typename T0> void CKdTree<T0>::addElemInternal(const T0 &element, SKdNode *node, unsigned int depth, const glitch::core::aabbox3df &box)
{
    if (depth == 0) {
        node->m_elements.push_back(element);
        return;
    }

    const int axis = node->m_axis;
    const char nextAxis = (axis + 1) % 3;
    glitch::core::aabbox3df childBox = box;
    if (isLowerThanPlane(element, axis, node->m_plane)) {
        if (!node->m_lower) {
            node->m_lower = m_nodePool.construct();
            node->m_lower->m_plane = getComponent(box.getCenter(), nextAxis);
            node->m_lower->m_axis = nextAxis;
        }
        (&childBox.MaxEdge.X)[axis] = node->m_plane;
        addElemInternal(element, node->m_lower, depth - 1, childBox);
    } else {
        if (!node->m_upper) {
            node->m_upper = m_nodePool.construct();
            node->m_upper->m_plane = getComponent(box.getCenter(), nextAxis);
            node->m_upper->m_axis = nextAxis;
        }
        (&childBox.MinEdge.X)[axis] = node->m_plane;
        addElemInternal(element, node->m_upper, depth - 1, childBox);
    }
}

template<typename T0> void CKdTree<T0>::removeElemInternal(const T0 &element, SKdNode *node)
{
    SKdNode *child = isLowerThanPlane(element, node->m_axis, node->m_plane) ? node->m_lower : node->m_upper;
    if (!child) {
        const int oldSize = node->m_elements.size();
        node->m_elements.erase(std::remove_if(node->m_elements.begin(), node->m_elements.end(), SEqPredicate(element)), node->m_elements.end());
        m_count -= oldSize - node->m_elements.size();
    } else {
        removeElemInternal(element, child);
    }
}

template<typename T0> void CKdTree<T0>::findKNearest(unsigned int count, const T0 &element, ElementVector &result) const
{
    unsigned int missing = count;
    DistanceQueue nearest;
    float maxDistance = 0.0f;
    findKNearestElemsInternal(missing, element, nearest, &m_root, maxDistance);
    while (!nearest.empty()) {
        result.push_back(*nearest.top().m_element);
        nearest.pop();
    }
}

// Collects the missing count of elements that are nearest to the given one
template<typename T0> void CKdTree<T0>::findKNearestElemsInternal(unsigned int &missing, const T0 &element, DistanceQueue &nearest, const SKdNode *node, float &maxDistance) const
{
    if (!node)
        return;

    if (!node->m_lower && !node->m_upper) {
        for (unsigned int i = 0; i < node->m_elements.size(); ++i) {
            SKdDistance entry;
            entry.m_element = &node->m_elements[i];
            entry.m_distance = distanceKdTree(element, node->m_elements[i]);
            if (missing == 0 && entry.m_distance < nearest.top().m_distance) {
                nearest.pop();
                maxDistance = nearest.top().m_distance;
                ++missing;
            }
            if (missing != 0) {
                if (entry.m_distance > maxDistance)
                    maxDistance = entry.m_distance;
                nearest.push(entry);
                --missing;
            }
        }
        return;
    }

    const SKdNode *nearChild;
    const SKdNode *farChild;
    if (isLowerThanPlane(element, node->m_axis, node->m_plane)) {
        nearChild = node->m_lower;
        farChild = node->m_upper;
    } else {
        nearChild = node->m_upper;
        farChild = node->m_lower;
    }
    findKNearestElemsInternal(missing, element, nearest, nearChild, maxDistance);
    const float planeDistance = getSquaredPlaneDistance(element, node->m_axis, node->m_plane);
    if (missing != 0 || planeDistance < maxDistance)
        findKNearestElemsInternal(missing, element, nearest, farChild, maxDistance);
}

template<typename T0> void CKdTree<T0>::findFarthestElemInternal(const T0 *&farthest, float &maxDistance, const SKdNode *node) const
{
    if (!node)
        return;

    if (!node->m_lower && !node->m_upper) {
        for (unsigned int i = 0; i < node->m_elements.size(); ++i) {
            const float distance = distanceKdTree(node->m_elements[i], m_boundingBox);
            if (distance > maxDistance) {
                maxDistance = distance;
                farthest = &node->m_elements[i];
            }
        }
        return;
    }

    if (node->m_lower)
        findFarthestElemInternal(farthest, maxDistance, node->m_lower);
    if (node->m_upper)
        findFarthestElemInternal(farthest, maxDistance, node->m_upper);
}
}}
