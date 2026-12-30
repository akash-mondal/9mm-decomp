#include "glitch/scene/CMeshCache.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CMeshCache::getMeshCount() const
{
    return (reinterpret_cast<int>(&*m_unk_8.end()) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 3;
}
