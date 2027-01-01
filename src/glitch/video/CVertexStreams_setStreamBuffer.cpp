#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video {

void CVertexStreams::setStreamBuffer(SVertexStream *stream, const boost::intrusive_ptr<IBuffer> &buffer, bool update)
{
    stream->m_unk_0 = buffer;
    updateHomogeneityInternal(update);
}

}}
