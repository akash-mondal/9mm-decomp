// glitch/video/IVideoDriver.h: draw() without an index list for the driver
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/scene/CMeshBuffer.h"

namespace glitch { namespace video {

void IVideoDriver::draw(const boost::intrusive_ptr<const CVertexStreams> &vertices, const CPrimitiveStream &primitives, CDriverBinding **binding)
{
    draw(vertices, primitives, binding, 0);
}

}}
