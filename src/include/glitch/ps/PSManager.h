#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size not seen
struct PSManager {
    HEADER_INLINE glitch::ps::IParticleSystem<glitch::ps::SParticle> *createPCloudSystem(bool); // 0x2e6498
    ~PSManager() {}
    static PSManager &getInstance() // 0x3cb084
    {
        static PSManager s_Instance;
        return s_Instance;
    }
    HEADER_INLINE glitch::ps::IParticleSystem<glitch::ps::GNPSParticle> *createGNPSSystem(bool); // 0x3d17d4
    template<typename M0, typename M1, typename M2, typename M3, typename M4, typename M5, typename M6, typename M7, typename M8, typename M9> glitch::ps::IParticleSystem<M0> *createParticleSystem(); // 0x2e6090
};
}}
