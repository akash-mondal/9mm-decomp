#include "game/CParticleArray.h"
#include "functions.h"
#include "globals.h"

unsigned int CParticleArray::size() const
{
    return (reinterpret_cast<int>(&*m_unk_0.end()) - reinterpret_cast<int>(&*m_unk_0.begin())) >> 2;
}

CParticleArray::~CParticleArray()
{
    clear();
}

void CParticleArray::clear()
{
    while ((reinterpret_cast<int>(&*m_unk_0.end()) - reinterpret_cast<int>(&*m_unk_0.begin())) >> 2) {
        erase(0);
    }
}
