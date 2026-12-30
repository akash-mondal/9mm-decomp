#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone)
struct CParticleArray {
    ~CParticleArray(); // 0x1200b2
    CParticleArray(); // 0x1201aa
    unsigned int size() const; // 0x11ffe6
    unsigned int getAvailable(); // 0x11fff6
    void erase(unsigned int); // 0x120006
    void clear(); // 0x120084
    int addNew(); // 0x1200f6
    glitch::core::vector3df &operator[](unsigned int); // 0x120674

    static unsigned char s_particlesMap[40]; // 0x597800
    static int s_particlesUsed; // 0x518c4c
    static unsigned char s_particlesArray[39616]; // 0x58dd40

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CParticleArray, 0xC); // estimated
AT(CParticleArray, m_unk_0, 0x0);
AT(CParticleArray, m_unk_8, 0x8);
