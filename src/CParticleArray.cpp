#include "game/CParticleArray.h"

FpsParticle CParticleArray::s_particlesArray[300];
std::bitset<300> CParticleArray::s_particlesMap;
int CParticleArray::s_particlesUsed = 0;

CParticleArray::CParticleArray()
{
}

FpsParticle &CParticleArray::addNew()
{
    int idx = 0;
    while (idx < s_particlesMap.size())
    {
        const bool used = s_particlesMap[idx];
        if (!used)
            break;
        ++idx;
    }
    if (idx >= s_particlesMap.size())
        printf("assert %s failed(%d) %s\n", "idx < s_particlesMap.size()", 70, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Glitch/SceneNodes/ParticleSystem/CFpsParticleArray.cpp");

    s_particlesMap[idx] = true;
    ++s_particlesUsed;
    m_unk_0.push_back(idx);
    return s_particlesArray[m_unk_0.back()];
}

CParticleArray::~CParticleArray()
{
    clear();
}

void CParticleArray::clear()
{
    while (size())
        erase(0);
}

void CParticleArray::erase(unsigned int off)
{
    if (off >= m_unk_0.size())
        printf("assert %s failed(%d) %s\n", "off < m_particles.size()", 37, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Glitch/SceneNodes/ParticleSystem/CFpsParticleArray.cpp");

    s_particlesMap[m_unk_0[off]] = false;
    --s_particlesUsed;
    m_unk_0[off] = m_unk_0.back();
    m_unk_0.pop_back();
}

unsigned int CParticleArray::getAvailable()
{
    return 300 - s_particlesUsed;
}

unsigned int CParticleArray::size() const
{
    return m_unk_0.size();
}
