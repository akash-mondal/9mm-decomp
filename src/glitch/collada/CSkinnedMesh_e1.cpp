#include "glitch/collada/CSkinnedMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"

int glitch::collada::CSkinnedMesh::getType() const
{
    return 2;
}

const glitch::core::aabbox3df &glitch::collada::CSkinnedMesh::getBoundingBox() const
{
    if (*reinterpret_cast<const unsigned char *>(&m_unk_58[2]) & 8) {
        computeBoundingBox();
    }
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_unk_24);
}
