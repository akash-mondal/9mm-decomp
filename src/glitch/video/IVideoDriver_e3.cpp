#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"

void glitch::video::IVideoDriver::flush()
{
    drawPendingBatch();
}

void glitch::video::IVideoDriver::pushRenderTarget(const boost::intrusive_ptr<glitch::video::IRenderTarget> &intrusive_ptr2)
{
    m_unk_110 = m_unk_110 | 4;
    m_unk_A0.push_back(intrusive_ptr2);
    intrusive_ptr2.get()->bind();
    m_unk_110 = m_unk_110 & 0xfffffffb;
}

void glitch::video::IVideoDriver::draw(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &intrusive_ptr2, const glitch::video::CPrimitiveStream &primitiveStream, glitch::video::CDriverBinding **driverBinding, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &intrusive_ptr3)
{
    if (primitiveStream.m_unk_8) {
        if (m_unk_60 & 0x100) {
            appendBatch(intrusive_ptr2, primitiveStream, driverBinding);
            return;
        }
        drawImpl(intrusive_ptr2, primitiveStream, driverBinding);
    }
}
