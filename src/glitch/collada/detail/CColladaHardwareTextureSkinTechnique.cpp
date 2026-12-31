// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/detail/CColladaHardwareTextureSkinTechnique.h"
#include "glitch/collada/SMatrix.h"
#include "glitch/collada/SSkin.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/collada/SSkinCache.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/dual_quaternion.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IShader.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include <cfloat>
#include <cstring>
#include "glitch/core/dimension2d.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/SMapTextureWrite.h"

namespace glitch {
namespace collada {
namespace detail {

namespace {

enum {
    PARAMETER_TEXTURE = 12,
    PARAMETER_TEXEL_SIZE = 13,
    PARAMETER_WEIGHTS = 15,
    CACHE_BOX = 8,
    CACHE_POINTERS = 0x10000,
    SKIN_ATTRIBUTES = 0x30000000,
    NO_PARAMETER = 0xffff,
    PROCESSED_BY_SHADER = 0x10,
};

inline video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > &parameters(video::CMaterial &material)
{
    return reinterpret_cast<video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > &>(material);
}

}

CColladaHardwareTextureSkinTechnique::CColladaHardwareTextureSkinTechnique(SSkin &skin, SSkinCache &cache)
    : IColladaSkinTechnique(skin, cache)
{
}

void CColladaHardwareTextureSkinTechnique::prepareCache()
{
    if (!(m_skinCache->m_unk_0 & 4)) {
        return;
    }

    preparePtrCache();

    video::ITexture *tex = m_skinCache->m_unk_28.get();
    if (!tex || tex->m_unk_C.Width < static_cast<int>(m_skin->m_unk_74 * 4)) {
        if (tex) {
            m_videoDriver->m_textureManager->removeTexture(m_skinCache->m_unk_28);
        }

        bool mipmapEnabled = (m_videoDriver->m_unk_60 >> 4) & 1;
        if (mipmapEnabled) {
            m_videoDriver->setOption(0x10, false);
        }

        int width = static_cast<int>(m_skin->m_unk_74 * 4);
        if (!(m_videoDriver->m_unk_74 & 0x20)) {
            int pot = 1;
            while (pot < width) {
                pot *= 2;
            }
            width = pot;
        }

        core::dimension2di size;
        size.Width = width;
        size.Height = 1;
        m_skinCache->m_unk_28 = m_videoDriver->m_textureManager->addTexture(
            size, "TextureSkin", static_cast<video::E_PIXEL_FORMAT>(0x1c), false);

        video::ITexture *newTex = m_skinCache->m_unk_28.get();
        if (newTex->m_unk_24 & 0x7000) {
            newTex->m_unk_24 &= ~0x7000u;
            newTex->m_unk_2C |= 4;
            newTex = m_skinCache->m_unk_28.get();
        }
        if (newTex->m_unk_24 & 0x38000) {
            newTex->m_unk_24 &= ~0x38000u;
            newTex->m_unk_2C |= 8;
        }

        if (mipmapEnabled) {
            m_videoDriver->setOption(0x10, true);
        }

        m_unk_14 = 1.0f / static_cast<float>(m_skinCache->m_unk_28.get()->m_unk_C.Width);
    }

    video::SMapTextureWrite mapWrite(
        m_skinCache->m_unk_28,
        0,
        static_cast<video::E_TEXTURE_CUBE_MAP_FACE>(0),
        static_cast<video::E_BUFFER_MAP_ACCESS>(4));

    float *dst = reinterpret_cast<float *>(mapWrite.m_unk_4);
    core::CMatrix4<float> mat(core::CMatrix4<float>::EM4CONST_IDENTITY);
    core::CMatrix4<float> transposed(core::CMatrix4<float>::EM4CONST_IDENTITY);

    int boneCount = static_cast<int>(m_skinCache->m_unk_10.size());
    for (int i = 0; i != boneCount; ++i) {
        mat = *m_skinCache->m_unk_10[i] * m_skin->m_unk_4[i] * m_skin->m_matrix;
        mat.getTransposed(transposed);
        std::memcpy(dst, transposed.pointer(), 16 * sizeof(float));
        dst += 16;
    }

    m_skinCache->m_unk_0 &= ~4;
}

core::aabbox3df CColladaHardwareTextureSkinTechnique::computeBoundingBox()
{
    preparePtrCache();

    const unsigned char jointCount = m_skinCache->m_unk_10.size();
    core::aabbox3df box;
    box.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    box.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
    if (m_skin->m_unk_8C) {
        for (int i = 0; i < jointCount; ++i) {
            const core::aabbox3df &bindBox = m_skin->m_unk_90[i];
            core::aabbox3df jointBox(bindBox.MinEdge, bindBox.MaxEdge);
            m_skinCache->m_unk_10[i]->transformBox(jointBox);
            box.addInternalBox(jointBox);
        }
    } else {
        for (int i = 0; i < jointCount; ++i) {
            box.addInternalPoint(m_skinCache->m_unk_10[i]->getTranslation());
        }
    }
    m_skinCache->m_unk_0 &= ~CACHE_BOX;
    return box;
}

void CColladaHardwareTextureSkinTechnique::skin(SSkinBuffer &skinBuffer, scene::CMeshBuffer *)
{
    prepareCache();

    std::map<unsigned int, SHardwareData>::iterator it = m_unk_18.find(skinBuffer.m_unk_4->getHashCode());
    if (it == m_unk_18.end()) {
        SHardwareData data;
        data.m_unk_0 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_TEXTURE), 0);
        data.m_unk_2 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_TEXEL_SIZE), 0);
        data.m_unk_4 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_WEIGHTS), 0);
        it = m_unk_18.insert(std::make_pair(skinBuffer.m_unk_4->getHashCode(), data)).first;
    }

    const unsigned short texelSizeId = it->second.m_unk_2;
    const unsigned short weightsId = it->second.m_unk_4;
    parameters(*skinBuffer.m_unk_4).setParameter(it->second.m_unk_0, 0, m_skinCache->m_unk_28);
    parameters(*skinBuffer.m_unk_4).setParameter(texelSizeId, 0, m_unk_14);

    if (weightsId != NO_PARAMETER) {
        core::vector4d<float> usedWeights(0.0f, 0.0f, 0.0f, 0.0f);
        usedWeights.X = m_skin->m_unk_98 > 0 ? 1.0f : 0.0f;
        usedWeights.Y = m_skin->m_unk_98 > 1 ? 1.0f : 0.0f;
        usedWeights.Z = m_skin->m_unk_98 > 2 ? 1.0f : 0.0f;
        usedWeights.W = m_skin->m_unk_98 > 3 ? 1.0f : 0.0f;
        parameters(*skinBuffer.m_unk_4).setParameter(weightsId, 0, usedWeights);
    }
}

bool CColladaHardwareTextureSkinTechnique::checkAvailability(const video::STechnique &technique) const
{
    const bool available = checkAvailabilityStatic(technique);
    if (available && m_skin->m_buffer) {
        m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    }
    return available;
}

bool CColladaHardwareTextureSkinTechnique::init(SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer, video::IVideoDriver *driver, bool)
{
    m_videoDriver = driver;
    initProxyBuffer(meshBuffer, skinBuffer, *m_skin, driver);
    m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    return false;
}

void CColladaHardwareTextureSkinTechnique::preparePtrCache()
{
    if (!(m_skinCache->m_unk_0 & CACHE_POINTERS)) {
        return;
    }

    m_skinCache->m_unk_10.resize(m_skin->m_unk_74, 0);
    const int jointCount = m_skin->m_unk_74;
    for (int i = 0; i < jointCount; ++i) {
        scene::ISceneNode *joint = m_sceneNode->getSceneNodeFromScopeID(m_skin->m_unk_78[i]);
        m_skinCache->m_unk_10[i] = joint ? &joint->getAbsoluteTransformation() : 0;
    }
    m_skinCache->m_unk_0 &= ~CACHE_POINTERS;
}

bool CColladaHardwareTextureSkinTechnique::checkAvailabilityStatic(const video::STechnique &technique)
{
    unsigned int attributes = 0;
    for (unsigned char i = 0; i < technique.getPassCount(); ++i) {
        attributes |= technique.m_renderPass[i].m_shader->m_unk_24;
    }
    return technique.m_renderPass[0].m_shader->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_TEXTURE), static_cast<video::E_SHADER_STAGE>(0), 0) != NO_PARAMETER
        && technique.m_renderPass[0].m_shader->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_TEXEL_SIZE), static_cast<video::E_SHADER_STAGE>(0), 0) != NO_PARAMETER
        && (attributes & SKIN_ATTRIBUTES) == SKIN_ATTRIBUTES;
}

int CColladaHardwareTextureSkinTechnique::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer)
{
    if (step == 1) {
        skin(skinBuffer, meshBuffer);
    }
    return PROCESSED_BY_SHADER;
}

void CColladaHardwareTextureSkinTechnique::attach(scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool CColladaHardwareTextureSkinTechnique::needOutputBuffer() const
{
    return false;
}

}
}

namespace video {

unsigned int CMaterial::getHashCode() const
{
    const unsigned char technique = getTechnique();
    if ((m_stateWithoutRenderState.m_unk_2 >> technique) & 1) {
        updateHashCode(technique);
    }
    return m_unk_C[technique];
}

}

}
