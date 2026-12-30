#include "glitch/video/CBatchDriver.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "functions.h"
#include "globals.h"

void glitch::video::CBatchDriver::draw(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &intrusive_ptr2, const glitch::video::CPrimitiveStream &primitiveStream, glitch::video::CDriverBinding **driverBinding, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &intrusive_ptr3)
{
    thisAppendBatch(intrusive_ptr2, primitiveStream, intrusive_ptr3);
}

glitch::video::CBatchDriver::~CBatchDriver()
{
}
