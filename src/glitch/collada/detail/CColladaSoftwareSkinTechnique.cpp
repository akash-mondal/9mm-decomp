// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/detail/CColladaSoftwareSkinTechnique.h"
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
    CACHE_MATRICES = 1,
    CACHE_BOX = 8,
    CACHE_POINTERS = 0x10000,
    ATTRIBUTE_NORMAL = 0x20000,
    ATTRIBUTES = 0x20001,
    ATTRIBUTES_WITH_TANGENT = 0x60001,
    TYPE_FLOAT = 6,
    BUFFER_IS_NEW = 4,
};

const video::E_BUFFER_READ_MAP_ACCESS READ = static_cast<video::E_BUFFER_READ_MAP_ACCESS>(1);
const video::E_BUFFER_MAP_ACCESS WRITE = static_cast<video::E_BUFFER_MAP_ACCESS>(4);

inline const video::IShader &getShader(const video::CMaterial &material)
{
    return *material.m_unk_4->getRenderPass(material.getTechnique(), 0).m_shader;
}

// the vectors of a stream are not packed
inline core::vector3df *advance(core::vector3df *vector, unsigned int stride)
{
    return reinterpret_cast<core::vector3df *>(reinterpret_cast<char *>(vector) + stride);
}

inline const core::vector3df *advance(const core::vector3df *vector, unsigned int stride)
{
    return reinterpret_cast<const core::vector3df *>(reinterpret_cast<const char *>(vector) + stride);
}

}

void CColladaSoftwareSkinTechnique::prepareCache()
{
    if (!(m_skinCache->m_unk_0 & CACHE_MATRICES)) {
        return;
    }

    preparePtrCache();
    m_skinCache->m_unk_4.resize(m_skin->m_unk_74, core::matrix4());
    const int jointCount = m_skinCache->m_unk_10.size();
    for (int i = 0; i != jointCount; ++i) {
        m_skinCache->m_unk_4[i] = *m_skinCache->m_unk_10[i] * m_skin->m_unk_4[i] * m_skin->m_matrix;
    }
    m_skinCache->m_unk_0 &= ~CACHE_MATRICES;
}

CColladaSoftwareSkinTechnique::CColladaSoftwareSkinTechnique(SSkin &skin, SSkinCache &cache)
    : m_skin(&skin), m_skinCache(&cache), m_sceneNode(0), m_unk_10(false)
{
}

void CColladaSoftwareSkinTechnique::skin(SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer)
{
    prepareCache();

    const unsigned int firstVertex = meshBuffer->m_primitiveStream.m_unk_C;
    const unsigned int endVertex = meshBuffer->m_primitiveStream.m_unk_10;

    video::CVertexStreams *inStreams = meshBuffer->m_unk_8.get();
    const video::SVertexStream &inPositionStream = inStreams->getStreams()[0];
    video::SVertexStream::SMapBuffer<const core::vector3df> inPositions(inPositionStream, READ);
    const core::vector3df *inPosition = &inPositions[firstVertex];
    const unsigned int inPositionStride = inPositionStream.m_unk_E;
    const video::SVertexStream *inNormalStream = inStreams->m_unk_4 & ATTRIBUTE_NORMAL ? &inStreams->getStreams()[1 + inStreams->m_unk_C] : inStreams->m_unk_10;

    video::CVertexStreams *outStreams = skinBuffer.m_meshBuffer->m_unk_8.get();
    video::SVertexStream &outPositionStream = outStreams->getStreams()[0];
    video::SVertexStream::SMapBuffer<core::vector3df> outPositions(outPositionStream, WRITE);
    const unsigned int outPositionStride = outPositionStream.m_unk_E;
    core::vector3df *outPosition = &outPositions[firstVertex];
    const unsigned int jointStride = 4 + m_skin->m_unk_98 * sizeof(float);

    video::SVertexStream *outNormalStream = 0;
    if (outStreams->m_unk_4 & ATTRIBUTE_NORMAL) {
        const unsigned char normalIndex = outStreams->m_unk_C + 1;
        outNormalStream = &outStreams->getStreams()[normalIndex];
        outStreams->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(18), &outStreams->getStreams()[1 + outStreams->m_unk_C], outStreams->m_unk_10);
    }

    const video::SVertexStream &jointStream = outStreams->getStreams()[skinBuffer.m_unk_12];
    video::SVertexStream::SMapBuffer<const unsigned char> jointIndices(jointStream, READ);
    const unsigned char *joints = &jointIndices[firstVertex];

    if (inNormalStream != inStreams->m_unk_10 && inNormalStream->m_unk_0 && outNormalStream->m_unk_0) {
        video::SVertexStream::SMapBuffer<core::vector3df> outNormals(*outNormalStream, WRITE);
        const unsigned int outNormalStride = outNormalStream->m_unk_E;
        core::vector3df *outNormal = &outNormals[firstVertex];
        video::SVertexStream::SMapBuffer<const core::vector3df> inNormals(*inNormalStream, READ);
        const unsigned int inNormalStride = inNormalStream->m_unk_E;
        const core::vector3df *inNormal = &inNormals[firstVertex];

        for (unsigned int i = firstVertex; i < endVertex; ++i) {
            const unsigned int weightCount = m_skin->m_unk_98;
            const float *weights = reinterpret_cast<const float *>(joints + 4);
            core::vector3df position(0.0f, 0.0f, 0.0f);
            core::vector3df normal(0.0f, 0.0f, 0.0f);
            unsigned int j = 0;
            while (j != weightCount) {
                const float weight = weights[j];
                if (weight == 0.0f) {
                    break;
                }
                const float *m = m_skinCache->m_unk_4[joints[j]].M;
                const float sx = inPosition->X * m[0] + inPosition->Y * m[4] + inPosition->Z * m[8] + m[12];
                const float sy = inPosition->X * m[1] + inPosition->Y * m[5] + inPosition->Z * m[9] + m[13];
                const float sz = inPosition->X * m[2] + inPosition->Y * m[6] + inPosition->Z * m[10] + m[14];
                position.X += weight * sx;
                position.Y += weight * sy;
                position.Z += weight * sz;
                normal.X += weight * (inNormal->X * m[0] + inNormal->Y * m[4] + inNormal->Z * m[8]);
                normal.Y += weight * (inNormal->X * m[1] + inNormal->Y * m[5] + inNormal->Z * m[9]);
                normal.Z += weight * (inNormal->X * m[2] + inNormal->Y * m[6] + inNormal->Z * m[10]);
                ++j;
            }
            joints += jointStride;
            *outPosition = position;
            *outNormal = normal;
            outPosition = advance(outPosition, outPositionStride);
            outNormal = advance(outNormal, outNormalStride);
            inPosition = advance(inPosition, inPositionStride);
            inNormal = advance(inNormal, inNormalStride);
        }
    } else {
        for (unsigned int i = firstVertex; i < endVertex; ++i) {
            const unsigned int weightCount = m_skin->m_unk_98;
            const float *weights = reinterpret_cast<const float *>(joints + 4);
            core::vector3df position(0.0f, 0.0f, 0.0f);
            for (unsigned int j = 0; j != weightCount; ++j) {
                const float weight = weights[j];
                if (weight == 0.0f) {
                    break;
                }
                const float *m = m_skinCache->m_unk_4[joints[j]].M;
                position.X += weight * (inPosition->X * m[0] + inPosition->Y * m[4] + inPosition->Z * m[8] + m[12]);
                position.Y += weight * (inPosition->X * m[1] + inPosition->Y * m[5] + inPosition->Z * m[9] + m[13]);
                position.Z += weight * (inPosition->X * m[2] + inPosition->Y * m[6] + inPosition->Z * m[10] + m[14]);
            }
            joints += jointStride;
            *outPosition = position;
            outPosition = advance(outPosition, outPositionStride);
            inPosition = advance(inPosition, inPositionStride);
        }
    }
}

bool CColladaSoftwareSkinTechnique::init(SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer, video::IVideoDriver *driver, bool skipProcessBuffer)
{
    scene::CMeshBuffer *proxy = initProxyBuffer(meshBuffer, skinBuffer, *m_skin, driver);
    video::CVertexStreams *streams = proxy->m_unk_8.get();
    video::SVertexStream *stream = streams->getStreams();
    streams->setStream(&stream[0], video::SVertexStreamData(0, 0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(TYPE_FLOAT), 3, 0), true);

    unsigned char next = 1;
    if (streams->m_unk_4 & ATTRIBUTE_NORMAL) {
        streams->setStream(&stream[1 + streams->m_unk_C], video::SVertexStreamData(0, 0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(TYPE_FLOAT), 3, 0), true);
        next = 2;
    }
    if (m_unk_10) {
        streams->setStream(&stream[next + streams->m_unk_C], video::SVertexStreamData(0, 0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(TYPE_FLOAT), 4, 0), true);
    }

    if (skipProcessBuffer) {
        return false;
    }

    const unsigned int attributes = m_unk_10 ? ATTRIBUTES_WITH_TANGENT : ATTRIBUTES;
    const boost::intrusive_ptr<scene::CMeshBuffer> skinned(proxy);
    driver->getProcessBuffer(static_cast<video::E_PROCESS_BUFFER_TYPE>(1), attributes & getShader(*skinBuffer.m_unk_4).m_unk_24, skinned, true);
    return true;
}

core::aabbox3df CColladaSoftwareSkinTechnique::computeBoundingBox()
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

int CColladaSoftwareSkinTechnique::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, SSkinBuffer &skinBuffer, scene::CMeshBuffer *meshBuffer)
{
    const unsigned int attributes = m_unk_10 ? ATTRIBUTES_WITH_TANGENT : ATTRIBUTES;
    const boost::intrusive_ptr<scene::CMeshBuffer> skinned = skinBuffer.m_meshBuffer;
    const int result = driver->getProcessBuffer(static_cast<video::E_PROCESS_BUFFER_TYPE>(step == 0), attributes & getShader(*skinBuffer.m_unk_4).m_unk_24, skinned, false);
    if (result & BUFFER_IS_NEW) {
        skin(skinBuffer, meshBuffer);
    }
    return result;
}

void CColladaSoftwareSkinTechnique::preparePtrCache()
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


void CColladaSoftwareSkinTechnique::attach(scene::ISceneNode *sceneNode)
{
    m_sceneNode = sceneNode;
}

bool CColladaSoftwareSkinTechnique::checkAvailability(const video::STechnique &) const
{
    return true;
}

bool CColladaSoftwareSkinTechnique::needOutputBuffer() const
{
    return true;
}

}
}
}
