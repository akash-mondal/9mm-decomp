#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include <bitset>
#include "glitch/ps/PSConstants.h"
#include "game/FpsParticle.h"

// size about 0xC (never allocated alone)
struct CParticleArray {
    ~CParticleArray(); // 0x1200b2
    CParticleArray(); // 0x1201aa
    unsigned int size() const; // 0x11ffe6
    unsigned int getAvailable(); // 0x11fff6
    void erase(unsigned int); // 0x120006
    void clear(); // 0x120084
    FpsParticle &addNew(); // 0x1200f6
    FpsParticle &operator[](unsigned int off) // 0x120674
    {
        if (off >= m_unk_0.size())
            printf("assert %s failed(%d) %s\n", "off < m_particles.size()", 0x1d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Glitch/SceneNodes/ParticleSystem/CFpsParticleArray.h");
        return s_particlesArray[m_unk_0[off]];
    }

    static std::bitset<300> s_particlesMap; // 0x597800
    static int s_particlesUsed; // 0x518c4c
    static FpsParticle s_particlesArray[300]; // 0x58dd40

    std::vector<int> m_unk_0; // +0x0
};
SIZE_IS(CParticleArray, 0xC); // estimated
AT(CParticleArray, m_unk_0, 0x0);
