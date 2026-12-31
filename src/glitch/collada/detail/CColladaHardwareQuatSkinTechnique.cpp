// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/detail/CColladaHardwareQuatSkinTechnique.h"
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

namespace glitch {
namespace collada {
namespace detail {

namespace {

enum {
    PARAMETER_QUATERNIONS = 14,
    PARAMETER_WEIGHTS = 15,
    CACHE_QUATERNIONS = 2,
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

CColladaHardwareQuatSkinTechnique::CColladaHardwareQuatSkinTechnique(SSkin &skin, SSkinCache &cache)
    : IColladaSkinTechnique(skin, cache)
{
}

core::aabbox3df CColladaHardwareQuatSkinTechnique::computeBoundingBox()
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

void CColladaHardwareQuatSkinTechnique::skin(SSkinBuffer &skinBuffer, scene::CMeshBuffer *)
{
    prepareCache();

    std::map<unsigned int, SHardwareData>::iterator it = m_unk_10.find(skinBuffer.m_unk_4->getHashCode());
    if (it == m_unk_10.end()) {
        const unsigned short firstId = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_QUATERNIONS), 0);
        const unsigned char firstIndex = skinBuffer.m_unk_4->getParameterDef(firstId)->m_subID;
        const unsigned short secondId = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_QUATERNIONS), firstId + 1);
        SHardwareData data;
        data.m_unk_0[firstIndex] = firstId;
        data.m_unk_0[skinBuffer.m_unk_4->getParameterDef(secondId)->m_subID] = secondId;
        data.m_unk_4 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_WEIGHTS), 0);
        it = m_unk_10.insert(std::make_pair(skinBuffer.m_unk_4->getHashCode(), data)).first;
    }

    const unsigned short weightsId = it->second.m_unk_4;
    const unsigned short realId = it->second.m_unk_0[0];
    const unsigned short dualId = it->second.m_unk_0[1];
    for (unsigned int i = 0; i < m_skinCache->m_unk_1C.size(); ++i) {
        parameters(*skinBuffer.m_unk_4).setParameter(realId, i, m_skinCache->m_unk_1C[i].getReal());
        parameters(*skinBuffer.m_unk_4).setParameter(dualId, i, m_skinCache->m_unk_1C[i].getDual());
    }

    if (weightsId != NO_PARAMETER) {
        core::vector4d<float> usedWeights(0.0f, 0.0f, 0.0f, 0.0f);
        usedWeights.X = m_skin->m_unk_98 > 0 ? 1.0f : 0.0f;
        usedWeights.Y = m_skin->m_unk_98 > 1 ? 1.0f : 0.0f;
        usedWeights.Z = m_skin->m_unk_98 > 2 ? 1.0f : 0.0f;
        usedWeights.W = m_skin->m_unk_98 > 3 ? 1.0f : 0.0f;
        parameters(*skinBuffer.m_unk_4).setParameter(weightsId, 0, usedWeights);
    }
}

void CColladaHardwareQuatSkinTechnique::prepareCache()
{
    if (!(m_skinCache->m_unk_0 & CACHE_QUATERNIONS)) {
        return;
    }

    preparePtrCache();
    m_skinCache->m_unk_1C.resize(m_skin->m_unk_74, core::dual_quaternion());
    const int jointCount = m_skinCache->m_unk_10.size();
    for (int i = 0; i != jointCount; ++i) {
        m_skinCache->m_unk_1C[i] = *m_skinCache->m_unk_10[i] * m_skin->m_unk_4[i] * m_skin->m_matrix;
    }
    m_skinCache->m_unk_0 &= ~CACHE_QUATERNIONS;
}

bool CColladaHardwareQuatSkinTechnique::init(SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer, video::IVideoDriver *driver, bool)
{
    initProxyBuffer(meshBuffer, skinBuffer, *m_skin, driver);
    m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    return false;
}

void CColladaHardwareQuatSkinTechnique::preparePtrCache()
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

bool CColladaHardwareQuatSkinTechnique::checkAvailability(const video::STechnique &technique) const
{
    const bool available = checkAvailabilityStatic(technique);
    if (available && m_skin->m_buffer) {
        m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    }
    return available;
}

bool CColladaHardwareQuatSkinTechnique::checkAvailabilityStatic(const video::STechnique &technique)
{
    unsigned int attributes = 0;
    for (unsigned char i = 0; i < technique.getPassCount(); ++i) {
        attributes |= technique.m_renderPass[i].m_shader->m_unk_24;
    }
    const video::IShader *shader = technique.m_renderPass[0].m_shader.get();
    const unsigned short firstId = shader->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_QUATERNIONS), static_cast<video::E_SHADER_STAGE>(0), 0);
    if (firstId == NO_PARAMETER) {
        return false;
    }
    const unsigned short secondId = shader->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_QUATERNIONS), static_cast<video::E_SHADER_STAGE>(0), firstId + 1);
    if (secondId == NO_PARAMETER) {
        return false;
    }
    const video::SShaderParameterDef *parameters = shader->m_parameterLists[0].m_parameters;
    if (parameters[firstId].m_subID == parameters[secondId].m_subID) {
        return false;
    }
    return (attributes & SKIN_ATTRIBUTES) == SKIN_ATTRIBUTES;
}

int CColladaHardwareQuatSkinTechnique::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer)
{
    if (step == 1) {
        skin(skinBuffer, meshBuffer);
    }
    return PROCESSED_BY_SHADER;
}

void CColladaHardwareQuatSkinTechnique::attach(scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool CColladaHardwareQuatSkinTechnique::needOutputBuffer() const
{
    return false;
}

}
}

namespace core {

dual_quaternion &dual_quaternion::operator=(const matrix4 &matrix)
{
    const quaternion rotation(matrix);
    return fromQuatAndTrans(rotation, matrix.getTranslation());
}

dual_quaternion &dual_quaternion::fromQuatAndTrans(const quaternion &rotation, const vector3df &translation)
{
    m_quaternion.W = rotation.W;
    m_quaternion.X = rotation.X;
    m_quaternion.Y = rotation.Y;
    m_quaternion.Z = rotation.Z;
    m_dual.W = -0.5f * (translation.X * m_quaternion.X + translation.Y * m_quaternion.Y + translation.Z * m_quaternion.Z);
    m_dual.X = 0.5f * (translation.X * m_quaternion.W + translation.Y * m_quaternion.Z - translation.Z * m_quaternion.Y);
    m_dual.Y = 0.5f * (-translation.X * m_quaternion.Z + translation.Y * m_quaternion.W + translation.Z * m_quaternion.X);
    m_dual.Z = 0.5f * (translation.X * m_quaternion.Y - translation.Y * m_quaternion.X + translation.Z * m_quaternion.W);
    return *this;
}

}

}
