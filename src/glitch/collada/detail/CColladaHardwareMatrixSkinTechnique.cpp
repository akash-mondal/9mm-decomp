// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/detail/CColladaHardwareMatrixSkinTechnique.h"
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
    PARAMETER_MATRICES = 11,
    PARAMETER_WEIGHTS = 15,
    CACHE_MATRICES = 1,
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

void CColladaHardwareMatrixSkinTechnique::prepareCache()
{
    if (!(m_skinCache->m_unk_0 & CACHE_MATRICES)) {
        return;
    }

    preparePtrCache();
    m_skinCache->m_unk_4.resize(m_skin->m_unk_74, core::matrix4());
    const int jointCount = m_skinCache->m_unk_10.size();
    for (int i = 0; i != jointCount; ++i) {
        m_skinCache->m_unk_4[i] = *m_skinCache->m_unk_10[i] * m_skin->m_unk_4[i];
        m_skinCache->m_unk_4[i] = m_skinCache->m_unk_4[i] * m_skin->m_matrix;
    }
    m_skinCache->m_unk_0 &= ~CACHE_MATRICES;
}

CColladaHardwareMatrixSkinTechnique::CColladaHardwareMatrixSkinTechnique(SSkin &skin, SSkinCache &cache)
    : m_skin(&skin), m_skinCache(&cache), m_sceneNode(0)
{
}

core::aabbox3df CColladaHardwareMatrixSkinTechnique::computeBoundingBox()
{
    preparePtrCache();

    const unsigned char jointCount = m_skinCache->m_unk_10.size();
    core::aabbox3df box;
    box.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    box.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
    if (m_skin->m_unk_8C) {
        for (int i = 0; i < jointCount; ++i) {
            core::aabbox3df jointBox(m_skin->m_unk_90 + 6 * i);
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

void CColladaHardwareMatrixSkinTechnique::skin(SSkinBuffer &skinBuffer, scene::CMeshBuffer *)
{
    prepareCache();

    typedef std::map<unsigned short, SHardwareData, std::less<unsigned short>, core::SAllocator<std::pair<const unsigned short, SHardwareData> > > HardwareDataMap;
    const std::pair<HardwareDataMap::iterator, bool> entry = m_unk_10.insert(HardwareDataMap::value_type(skinBuffer.m_unk_4->m_unk_4->m_unk_C, SHardwareData()));
    SHardwareData &data = entry.first->second;
    if (entry.second) {
        data.m_unk_0 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_MATRICES), 0);
        data.m_unk_2 = skinBuffer.m_unk_4->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_WEIGHTS), 0);
    }

    const unsigned short weightsId = data.m_unk_2;
    const unsigned short matricesId = data.m_unk_0;
    for (unsigned int i = 0; i < m_skinCache->m_unk_4.size(); ++i) {
        parameters(*skinBuffer.m_unk_4).setParameter(matricesId, i, m_skinCache->m_unk_4[i]);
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

bool CColladaHardwareMatrixSkinTechnique::init(SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer, video::IVideoDriver *driver, bool)
{
    initProxyBuffer(meshBuffer, skinBuffer, *m_skin, driver);
    m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    return false;
}

void CColladaHardwareMatrixSkinTechnique::preparePtrCache()
{
    if (!(m_skinCache->m_unk_0 & CACHE_POINTERS)) {
        return;
    }

    m_skinCache->m_unk_10.resize(m_skin->m_unk_74, 0);
    int i;
    const int jointCount = m_skin->m_unk_74;
    for (i = 0; i < jointCount; ++i) {
        scene::ISceneNode *joint = m_sceneNode->getSceneNodeFromScopeID(m_skin->m_unk_78[i]);
        m_skinCache->m_unk_10[i] = joint ? &joint->getAbsoluteTransformation() : 0;
    }
    m_skinCache->m_unk_0 &= ~CACHE_POINTERS;
}


bool CColladaHardwareMatrixSkinTechnique::checkAvailability(const video::STechnique &technique) const
{
    const bool available = checkAvailabilityStatic(technique);
    if (available && m_skin->m_buffer) {
        m_skin->m_buffer->setUsage(static_cast<video::E_BUFFER_USAGE>(0));
    }
    return available;
}

template<typename T, typename U> inline bool hIsLessRef(const T &a, const U &b) { return a < b; }

bool CColladaHardwareMatrixSkinTechnique::checkAvailabilityStatic(const video::STechnique &technique)
{
    unsigned int attributes = 0;
    for (unsigned char i = 0; hIsLessRef(i, technique.getPassCount()); ++i) {
        attributes |= technique.m_renderPass[i].m_shader->m_unk_24;
    }
    return technique.m_renderPass[0].m_shader->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_MATRICES), static_cast<video::E_SHADER_STAGE>(0), 0) != NO_PARAMETER
        && (attributes & SKIN_ATTRIBUTES) == SKIN_ATTRIBUTES;
}

int CColladaHardwareMatrixSkinTechnique::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer)
{
    if (step == 1) {
        skin(skinBuffer, meshBuffer);
    }
    return PROCESSED_BY_SHADER;
}

void CColladaHardwareMatrixSkinTechnique::attach(scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool CColladaHardwareMatrixSkinTechnique::needOutputBuffer() const
{
    return false;
}

}
}
}
