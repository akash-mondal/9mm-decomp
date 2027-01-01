// Setters for the render state of a material (first pass of the technique in use)
#include "std.h"
#include "fwd.h"
#include "functions.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"

namespace glitch { namespace video {

static inline SRenderPass &getRenderPass(const boost::intrusive_ptr<CMaterial> &material)
{
    const unsigned char technique = material->getTechnique();
    return material->m_unk_4->getRenderPass(technique, 0);
}

void setPolygonModeBack(const boost::intrusive_ptr<CMaterial> &material, E_POLYGON_MODE value)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_4;
    const unsigned int oldMode = (previous & 0xc000) >> 14;
    pass.m_unk_4 = (previous & ~0xc000u) | (value << 14);
    if (static_cast<E_POLYGON_MODE>((previous & 0xc000) >> 14) != value)
        pass.m_unk_30 = true;
}

void setPolygonModeFront(const boost::intrusive_ptr<CMaterial> &material, E_POLYGON_MODE value)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_4;
    pass.m_unk_4 = (previous & ~0x3000u) | (value << 12);
    if (static_cast<E_POLYGON_MODE>((previous & 0x3000) >> 12) != value)
        pass.m_unk_30 = true;
}

void setDepthMask(const boost::intrusive_ptr<CMaterial> &material, bool enable)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_4;
    if (enable)
        pass.m_unk_4 = previous | 0x100000;
    else
        pass.m_unk_4 = previous & ~0x100000;
    if (static_cast<bool>((previous & 0x100000) >> 20) != enable)
        pass.m_unk_30 = true;
}

void setDepthFunc(const boost::intrusive_ptr<CMaterial> &material, E_COMPARE_FUNC value)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_0;
    pass.m_unk_0 = (previous & ~0x38000000u) | (value << 27);
    if (static_cast<E_COMPARE_FUNC>((previous & 0x38000000) >> 27) != value)
        pass.m_unk_30 = true;
}

void setDepthTestEnable(const boost::intrusive_ptr<CMaterial> &material, bool enable)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_4;
    if (enable)
        pass.m_unk_4 = previous | 0x80000;
    else
        pass.m_unk_4 = previous & ~0x80000;
    if (static_cast<bool>((previous & 0x80000) >> 19) != enable)
        pass.m_unk_30 = true;
}

void setColorMask(const boost::intrusive_ptr<CMaterial> &material,
    bool red, bool green, bool blue, bool alpha)
{
    setColorMask(material, material->getTechnique(), red, green, blue, alpha);
}

void setBlendEnable(const boost::intrusive_ptr<CMaterial> &material, bool enable)
{
    SRenderPass &pass = getRenderPass(material);
    const unsigned int previous = pass.m_unk_4;
    if (enable)
        pass.m_unk_4 = previous | 0x10000;
    else
        pass.m_unk_4 = previous & ~0x10000;
    if (static_cast<bool>((previous & 0x10000) >> 16) != enable)
        pass.m_unk_30 = true;
}

}}

