#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace core {
// size about 0x54 (never allocated alone), from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >
template<typename T0> struct CKdTree {
    struct SEqPredicate;
    struct SKdDistance;
    struct SKdNode;
    struct SEqPredicate {
        explicit SEqPredicate(const T0 &element) : m_element(element) {}
        bool operator()(const T0 &other) const { return m_element == other; }

        const T0 &m_element;
    };
    // size 0x8, from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >::SKdDistance
    struct SKdDistance {
        bool operator<(const SKdDistance &other) const { return m_unk_0 < other.m_unk_0; }

        float m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    // size about 0x1C (never allocated alone), from glitch::core::CKdTree<std::pair<unsigned int, glitch::core::aabbox3df> >::SKdNode
    struct SKdNode {

        __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > > m_unk_0; // +0x0
        __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > > m_unk_4; // +0x4
        char pad_8[4]; // +0x8
        float m_unk_C; // +0xC
        typename glitch::core::CKdTree<T0>::SKdNode *m_unk_10; // +0x10
        typename glitch::core::CKdTree<T0>::SKdNode *m_unk_14; // +0x14
        char m_unk_18; // +0x18
        char pad_19[3]; // +0x19
    };
    ~CKdTree();
    HEADER_INLINE CKdTree(const glitch::core::aabbox3df &, unsigned int); // 0x3acc40
    HEADER_INLINE void findFarthestElemInternal(const T0 *&, float &, const typename glitch::core::CKdTree<T0>::SKdNode *) const; // 0x3acce4
    HEADER_INLINE void findKNearestElemsInternal(unsigned int &, const T0 &, std::priority_queue<typename glitch::core::CKdTree<T0>::SKdDistance, std::vector<typename glitch::core::CKdTree<T0>::SKdDistance>, std::less<typename glitch::core::CKdTree<T0>::SKdDistance> > &, const typename glitch::core::CKdTree<T0>::SKdNode *, float &) const; // 0x3acdc0
    HEADER_INLINE void findKNearest(unsigned int, const T0 &, std::vector<T0, glitch::core::SAllocator<T0> > &) const; // 0x3acfd4
    HEADER_INLINE void removeElemInternal(const T0 &, typename glitch::core::CKdTree<T0>::SKdNode *); // 0x3ad080
    HEADER_INLINE void addElemInternal(const T0 &, typename glitch::core::CKdTree<T0>::SKdNode *, unsigned int, const glitch::core::aabbox3df &); // 0x3ad152

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    bool m_unk_18; // +0x18
    boost::object_pool<typename glitch::core::CKdTree<T0>::SKdNode, boost::default_user_allocator_new_delete> m_unk_1C; // +0x1C
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    unsigned int m_unk_34; // +0x34
    glitch::core::aabbox3df m_unk_38; // +0x38
    int m_unk_50; // +0x50
};
}}
