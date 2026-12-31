#include "glitch/video/CMaterialRenderer.h"

namespace glitch { namespace video {
unsigned short CMaterialRenderer::getParameterID(E_SHADER_PARAMETER_TYPE type, unsigned short first) const
{
    unsigned int result = 0xffff;
    for (unsigned short id = first; id < m_unk_E; ++id) {
        if (m_unk_20[id].m_type == type) {
            result = id;
            break;
        }
    }
    return result;
}
} }
