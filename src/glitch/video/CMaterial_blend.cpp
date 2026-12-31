#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"

namespace glitch { namespace video {

// In a file of its own: its callers must see a call and not the body.
bool CMaterial::getBlendEnable() const
{
    return static_cast<unsigned char>(m_unk_4->getRenderPass(getTechnique(), 0).m_unk_4 >> 16) & 1;
}

}}
