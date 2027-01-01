#include "glitch/scene/CBatchMesh.h"

namespace glitch { namespace scene {

void CBatchMesh::SSegment::setSourceBuffer(const CMeshBuffer *meshBuffer, const core::aabbox3df *boundingBox)
{
    if (meshBuffer)
        setBoundingBox(boundingBox);
    else
        setBoundingBox(0);
    m_meshBuffer = meshBuffer;
}

}}
