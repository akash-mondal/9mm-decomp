// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/detail/IColladaSkinTechnique.h"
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
#include <cstring>

namespace glitch {
namespace collada {
namespace detail {

scene::CMeshBuffer *IColladaSkinTechnique::initProxyBuffer(scene::CMeshBuffer *meshBuffer, SSkinBuffer &skinBuffer, SSkin &skin, video::IVideoDriver *driver)
{
    enum { SKIN_STREAMS = 0x30040000, ALL_BUT_SKIN_STREAMS = 0xcfffffff, ATTRIBUTE_JOINT_INDICES = 29, TYPE_BYTE = 1, TYPE_FLOAT = 6 };

    scene::CMeshBuffer *proxy = skinBuffer.m_meshBuffer.get();
    if (!proxy) {
        proxy = new scene::CMeshBuffer(meshBuffer->m_unk_8->m_unk_4 | SKIN_STREAMS, meshBuffer->m_primitiveStream, true);
        skinBuffer.m_meshBuffer = proxy;
        skinBuffer.m_unk_12 = proxy->m_unk_8->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(ATTRIBUTE_JOINT_INDICES), proxy->m_unk_8->getStreams(), proxy->m_unk_8->m_unk_10) - proxy->m_unk_8->getStreams();
    }

    unsigned char texCoordCount = meshBuffer->m_unk_8->m_unk_C;
    const video::CVertexStreams *source = meshBuffer->m_unk_8.get();
    video::CVertexStreams *target = proxy->m_unk_8.get();
    for (unsigned char i = 0; i != texCoordCount; ++i) {
        const unsigned int packed = 8 << i;
        if (source->m_unk_E & packed) {
            // two vectors for each texture coordinate: offset and scale
            target->m_unk_E |= packed;
            const core::vector3df &scale = reinterpret_cast<const core::vector3df *>(source->m_unk_10)[2 * i + 3];
            reinterpret_cast<core::vector3df *>(target->m_unk_10)[2 * i + 3].set(scale.X, scale.Y, scale.Z);
            const core::vector3df &offset = reinterpret_cast<const core::vector3df *>(source->m_unk_10)[2 * (i + 1)];
            reinterpret_cast<core::vector3df *>(target->m_unk_10)[2 * (i + 1)].set(offset.X, offset.Y, offset.Z);
        } else {
            target->m_unk_E &= ~packed;
        }
    }

    const unsigned int vertexCount = meshBuffer->getVertexStreams()->m_data;
    target->m_data = vertexCount;
    target->setStreams(meshBuffer->m_unk_8, ALL_BUT_SKIN_STREAMS, 0, true);

    video::SVertexStream *jointStream = &target->getStreams()[skinBuffer.m_unk_12];
    const unsigned int stride = 4 + skin.m_unk_98 * sizeof(float);
    if (!skin.m_buffer || skin.m_buffer->m_unk_C < meshBuffer->getVertexStreams()->m_data * stride) {
        skin.m_buffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), static_cast<video::E_BUFFER_USAGE>(4), meshBuffer->getVertexStreams()->m_data * stride, skin.m_unk_80, false);
    }
    target->setStream(jointStream, video::SVertexStreamData(skin.m_buffer, 0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(TYPE_BYTE), 4, stride), true);
    target->setStream(jointStream - 1, video::SVertexStreamData(skin.m_buffer, 4, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(TYPE_FLOAT), skin.m_unk_98, stride), true);
    return proxy;
}

IColladaSkinTechnique::~IColladaSkinTechnique()
{
}

}
}
}
