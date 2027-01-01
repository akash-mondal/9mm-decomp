#include "glitch/ps/PSConstants.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"



namespace glitch {
namespace video {
void IRenderTarget::setViewport(const core::recti &viewport)
{
    m_unk_1C = viewport;
    m_unk_1C.clipAgainst(core::recti(core::position2d<int>(0, 0), m_unk_C));
    if (m_videoDriver->m_unk_A0.back().get() == this)
        m_videoDriver->setViewportImpl(m_unk_1C);
}
}
}

namespace glitch {
namespace video {
IRenderTarget::IRenderTarget(IVideoDriver *driver, const core::dimension2di &size)
    : IReferenceCounted(0), m_videoDriver(driver), m_unk_C(size), m_unk_14(0, 0), m_unk_1C(0, 0, size.Width, size.Height)
{
}
}
}
