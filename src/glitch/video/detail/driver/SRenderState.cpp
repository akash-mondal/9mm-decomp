#include "glitch/video/detail/driver/SRenderState.h"

namespace glitch { namespace video {

detail::driver::SRenderState::SRenderState()
    : m_unk_4(0, 0, 0, 0), m_unk_8(1.0f), m_unk_C(0.0f), m_unk_10(1.0f), m_unk_14(0, 0, 0, 0)
{
    m_unk_0 = 0x1f00ff;
}

}}
