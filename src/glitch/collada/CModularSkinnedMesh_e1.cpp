#include "glitch/collada/CModularSkinnedMesh.h"
#include "functions.h"
#include "globals.h"

bool glitch::collada::CModularSkinnedMesh::needOutputBuffer() const
{
    return m_unk_58;
}

int glitch::collada::CModularSkinnedMesh::getCategoryCount() const
{
    return m_instanceModularSkin->m_unk_0;
}

unsigned int glitch::collada::CModularSkinnedMesh::getMeshBufferCount() const
{
    return (reinterpret_cast<int>(&*m_unk_30.end()) - reinterpret_cast<int>(&*m_unk_30.begin())) >> 5;
}

int glitch::collada::CModularSkinnedMesh::getType() const
{
    return 3;
}

const char *glitch::collada::CModularSkinnedMesh::getCategoryName(int value) const
{
    if (m_instanceModularSkin->m_unk_0 > value) {
        return *reinterpret_cast<char **>(value * 0x10 + m_instanceModularSkin->m_unk_4);
    }
    return 0;
}

const glitch::core::aabbox3df &glitch::collada::CModularSkinnedMesh::getBoundingBox() const
{
    if (m_unk_59) {
        computeBoundingBox();
    }
    return m_unk_40;
}

glitch::collada::CModularSkinnedMesh::~CModularSkinnedMesh()
{
}
