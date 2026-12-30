#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/ps/PForce.h"
#include "glitch/ps/SParticle.h"
#include "glitch/ps/GNPSParticle.h"

namespace glitch { namespace ps {
inline float sortDepth(const SParticle &particle) { return particle.m_unk_60; }
inline float sortDepth(const GNPSParticle &particle) { return particle.m_unk_98; }

// far particles first
template<typename T0> struct AlphaSort {
    bool operator()(const T0 &a, const T0 &b) const { return sortDepth(b) < sortDepth(a); }
};

template<typename T0> struct SortPriorityForce {
    bool operator()(const PForce<T0> *a, const PForce<T0> *b) const { return a->m_unk_8 < b->m_unk_8; }
};

// finds the force with the same kind of parameters
template<typename T0> struct CompareForce {
    explicit CompareForce(const PForce<T0> *force) : m_force(force) {}
    bool operator()(const PForce<T0> *other) const { return m_force->m_parameters_type == other->m_parameters_type; }

    const PForce<T0> *m_force;
};

// lets a particle grow older; true when its life is over
template<typename T0> struct AgeNKillCheck {
    explicit AgeNKillCheck(float elapsed) : m_elapsed(elapsed) {}
    bool operator()(T0 &particle) const
    {
        particle.m_unk_58 += m_elapsed;
        return particle.m_unk_58 >= particle.m_unk_5C || particle.m_unk_58 < 0.0f;
    }

    float m_elapsed;
};
}}
