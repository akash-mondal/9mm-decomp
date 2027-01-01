// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "compare.h"
#include "glitch/core/STransformPositionComponent.h"
#include "glitch/video/CGenericBaker.h"
#include "glitch/core/copyComponents.h"
#include "glitch/scene/CAppendMeshBuffer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

namespace glitch {

namespace video {

enum { NO_RENDERER = 0xffff };

inline const SShaderParameterDef *findParameterDef(const CMaterial &material, unsigned short id)
{
    const CMaterialRenderer *renderer = material.m_unk_4.get();
    return id < renderer->m_unk_E ? &renderer->m_unk_20[id] : 0;
}

boost::intrusive_ptr<CMaterial> CGenericBaker::getBatchMaterial(const boost::intrusive_ptr<const CMaterial> &material, unsigned char techniqueIndex) const
{
    CMaterialRenderer *renderer = material->m_unk_4.get();
    CMaterialRendererManager *manager = renderer->m_videoDriver->m_unk_B4;

    if (m_unk_10 == NO_RENDERER) {
        const core::stringc name = core::randomString(20);
        const SRenderPass *pass = renderer->m_unk_18[techniqueIndex].m_renderPass;
        manager->beginMaterialRenderer(name.c_str(), true);
        manager->beginTechnique("ZeTechnique", true);
        manager->addRenderPass(boost::intrusive_ptr<const IShader>(m_shader), pass->getRenderState(), *reinterpret_cast<const detail::material::SRenderState *>(pass));
        manager->endTechnique(true, renderer->getBindedLightCount(techniqueIndex, 0));
        manager->endMaterialRenderer();

        CGenericBaker *self = const_cast<CGenericBaker *>(this);
        self->m_unk_10 = manager->getId(name.c_str());
        const boost::intrusive_ptr<CMaterialRenderer> batchRenderer = manager->get(m_unk_10);
        reinterpret_cast<detail::IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> > *>(batchRenderer.get())->initParametersToIdentity();
        self->m_unk_14 = manager->getMaterialInstance(m_unk_10, false);
    } else if (std::memcmp(&renderer->m_unk_18[techniqueIndex].m_renderPass->getRenderState(), &m_unk_14->m_unk_4->m_unk_18[0].m_renderPass->getRenderState(), sizeof(detail::renderpass::SRenderState)) != 0) {
        m_unk_14->m_unk_4->setRenderState(0, 0, renderer->m_unk_18[techniqueIndex].m_renderPass->getRenderState());
    }

    m_unk_14->getTechnique();
    initParameters(material, techniqueIndex);
    return m_unk_14;
}

void CGenericBaker::bake(const boost::intrusive_ptr<const CVertexStreams> &source, const CPrimitiveStream &sourcePrimitives, const CMaterial *sourceMaterial, unsigned char technique, const unsigned char *sourceMap, const boost::intrusive_ptr<CVertexStreams> &target, CPrimitiveStream &targetPrimitives, const CMaterial *, const unsigned char *targetMap, const IVideoDriver *driver, unsigned int firstVertex, unsigned int lastVertex, unsigned int firstPrimitive, unsigned int lastPrimitive, unsigned int targetVertex, unsigned int targetPrimitive, unsigned int attributeMask) const
{
    core::overridePrimitiveStream(sourcePrimitives, firstPrimitive, lastPrimitive, targetPrimitives, targetPrimitive, targetVertex - firstVertex);
    core::overrideVertexStreams<true, false, true>(sourceMap, source, firstVertex, lastVertex, targetMap, target, sourceMaterial, technique, driver, targetVertex, attributeMask);
}

bool CGenericBaker::isCompatible(const boost::intrusive_ptr<const CMaterial> &material, unsigned char technique) const
{
    const CMaterial *other = material.get();
    if (!other)
        return false;
    return m_unk_14->equals(0, *other, technique);
}

void CGenericBaker::configureAppendBuffer(const boost::intrusive_ptr<scene::CAppendMeshBuffer> &buffer) const
{
    buffer->reset();
    unsigned int position = 0;
    unsigned short offset = 0;
    for (const SShaderVertexAttributeDef *def = m_shader->m_unk_10; isDifferent(def, m_shader->m_unk_10 + m_shader->m_unk_28); ++def) {
        const E_VERTEX_ATTRIBUTE attribute = static_cast<E_VERTEX_ATTRIBUTE>(def->m_type);
        switch (attribute) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            buffer->configureStream(attribute, position, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(core::VALUE_FLOAT), 2);
            offset += 2 * sizeof(float);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            buffer->configureStream(attribute, position, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(core::VALUE_FLOAT), 2);
            offset += 2 * sizeof(float);
            break;
        case 0:
        case 17:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            buffer->configureStream(attribute, position, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(core::VALUE_FLOAT), 3);
            offset += 3 * sizeof(float);
            break;
        case 18:
        case 19:
            buffer->configureStream(attribute, position, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1), 4);
            offset += sizeof(SColor);
            break;
        }
        position = offset;
        const unsigned int type = def->m_type;
        m_vertexAttributeMap->m_unk_4[type] = type;
    }
    buffer->adjustStride(offset);
}

CGenericBaker::~CGenericBaker()
{
}

CGenericBaker::CGenericBaker(const IShader *shader)
    : IBatchBaker(1), m_shader(shader), m_vertexAttributeMap(new CVertexAttributeMap(0)), m_unk_10(0xffff)
{
}

// Copies the values of the parameters that the shader has in both materials
void CGenericBaker::initParameters(const boost::intrusive_ptr<const CMaterial> &material, unsigned char technique) const
{
    const SRenderPass *pass = m_unk_14->m_unk_4->m_unk_18[0].m_renderPass;
    const unsigned short *targetIds = static_cast<const unsigned short *>(pass->m_unk_24);
    const unsigned short *sourceIds = static_cast<const unsigned short *>(material->m_unk_4->m_unk_18[technique].m_renderPass->m_unk_24);
    for (int stage = 0; stage < 2; ++stage) {
        const unsigned short count = pass->m_shader->m_parameterLists[stage].m_count - pass->m_shader->m_parameterLists[stage].m_automaticCount;
        const unsigned short *targetId = targetIds;
        const unsigned short *sourceId = sourceIds;
        for (unsigned short i = 0; i != count; ++i) {
            const unsigned short targetIndex = *targetId++;
            const SShaderParameterDef *targetDef = findParameterDef(*m_unk_14, targetIndex);
            const unsigned short sourceIndex = *sourceId++;
            const SShaderParameterDef *sourceDef = findParameterDef(*material, sourceIndex);
            if (targetDef && sourceDef)
                core::copyParameter(m_unk_14, targetIndex, material, sourceIndex);
        }
        sourceIds += count;
        targetIds += count;
    }
}

const boost::intrusive_ptr<CVertexAttributeMap> &CGenericBaker::getVertexAttributeMap() const
{
    return m_vertexAttributeMap;
}

}

}

namespace glitch { namespace core {

void STransformPositionComponent::setConvertType(void *)
{
    if (definitelyIdentityMatrix)
        return;
    vector3df offset = *m_offset;
    const float x = offset.X * M[0] + offset.Y * M[4] + offset.Z * M[8] + M[12];
    const float y = offset.X * pointer()[1] + offset.Y * M[5] + offset.Z * M[9] + M[13];
    const float z = offset.X * M[2] + offset.Y * M[6] + offset.Z * M[10] + M[14];
    M[12] = x;
    M[13] = y;
    M[14] = z;
    definitelyIdentityMatrix = false;
    postScale(*m_scale);
}


}}
