// glitch/video/CGenericBaker_m1.cpp
#include "glitch/video/CGenericBaker.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/IShader.h"
#include <cstring>

namespace glitch { namespace core {
extern stringc randomString(int);
}}

namespace glitch { namespace video {

namespace detail {
template<typename T0, typename T1>
struct IMaterialParameters;
}

boost::intrusive_ptr<CMaterial> CGenericBaker::getBatchMaterial(const boost::intrusive_ptr<const CMaterial> &material, unsigned char techniqueIndex) const
{
    CMaterialRenderer *renderer = material->m_unk_4.get();
    CMaterialRendererManager *manager = renderer->m_videoDriver->m_unk_B4;

    if (m_unk_10 == 0xffff) {
        core::stringc name = core::randomString(20);
        const detail::renderpass::SRenderState *renderState =
            *reinterpret_cast<const detail::renderpass::SRenderState *const *>(renderer->m_unk_18 + techniqueIndex * 0xc + 8);
        manager->beginMaterialRenderer(name.c_str(), true);
        manager->beginTechnique("ZeTechnique", true);
        boost::intrusive_ptr<const IShader> shader(m_shader);
        manager->addRenderPass(shader, *renderState, *reinterpret_cast<const detail::material::SRenderState *>(renderState));
        unsigned short lightCount = static_cast<unsigned short>(renderer->getBindedLightCount(techniqueIndex, 0));
        manager->endTechnique(true, lightCount);
        manager->endMaterialRenderer();

        unsigned short id = static_cast<unsigned short>(manager->getId(name.c_str()));
        const_cast<CGenericBaker *>(this)->m_unk_10 = id;
        boost::intrusive_ptr<CMaterialRenderer> batchRenderer = (id < manager->m_entries.size()) ? manager->m_entries[id].m_value : boost::intrusive_ptr<CMaterialRenderer>();
        const_cast<CGenericBaker *>(this)->m_unk_14 = manager->getMaterialInstance(m_unk_10, false);
    } else {
        CMaterial *batchMaterial = m_unk_14.get();
        const detail::renderpass::SRenderState *srcState =
            *reinterpret_cast<const detail::renderpass::SRenderState *const *>(renderer->m_unk_18 + techniqueIndex * 0xc + 8);
        const detail::renderpass::SRenderState *dstState =
            *reinterpret_cast<const detail::renderpass::SRenderState *const *>(batchMaterial->m_unk_4->m_unk_18 + 8);
        if (std::memcmp(srcState, dstState, 0x20) != 0) {
            batchMaterial->m_unk_4->setRenderState(0, 0, *srcState);
        }
    }

    m_unk_14->getTechnique();
    initParameters(material, techniqueIndex);
    return m_unk_14;
}

}}
