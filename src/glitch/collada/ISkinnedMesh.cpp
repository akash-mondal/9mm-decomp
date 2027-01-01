// glitch/collada/ISkinnedMesh.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSHalf.h"
#include "glitch/collada/ISkinnedMesh.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace collada {

namespace {

const unsigned int SKINNED_ATTRIBUTES = 1 << video::EVA_POSITION | 1 << video::EVA_NORMAL;

inline unsigned int getAttributeMask(const boost::intrusive_ptr<video::CMaterial> &material)
{
    const unsigned char technique = material->getTechnique();
    return read_again(material->m_unk_4)->getRenderPass(technique, 0).m_shader->m_unk_24;
}

}

void ISkinnedMesh::setIsSkinningEnabled(bool isEnabled)
{
    m_isSkinningEnabled = isEnabled;
}

void ISkinnedMesh::setBoundingBox(const core::aabbox3df &)
{
}

void ISkinnedMesh::releaseProcessBuffer(video::IVideoDriver *driver, unsigned int index)
{
    const bool wasSkinningEnabled = m_isSkinningEnabled;
    if (!wasSkinningEnabled)
        setIsSkinningEnabled(true);

    scene::CMeshBuffer *buffer = getMeshBuffer(index).get();
    driver->releaseProcessBuffer(video::EPBT_0, buffer->m_unk_8, buffer->m_primitiveStream.m_unk_C, getAttributeMask(getMaterial(index)) & SKINNED_ATTRIBUTES, 0);
    setBufferFlag(index, false);

    if (!wasSkinningEnabled)
        setIsSkinningEnabled(false);
}

void ISkinnedMesh::setTransform(video::IVideoDriver *driver, const core::matrix4 &transform)
{
    if (m_isSkinningEnabled || (m_unk_14 & 1))
        driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);
    else
        driver->setTransform(video::ETS_WORLD, transform);
}

core::matrix4 ISkinnedMesh::getTransform(const core::matrix4 &transform) const
{
    if (m_isSkinningEnabled || (m_unk_14 & 1))
        return core::IdentityMatrix;
    return transform;
}

}}
