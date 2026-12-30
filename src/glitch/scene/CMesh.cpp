#include "glitch/scene/CMesh.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CMesh::getMeshBufferCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_8.end()) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 2) * -0x55555555;
}
