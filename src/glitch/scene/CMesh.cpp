#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"



namespace glitch {
namespace scene {
boost::intrusive_ptr<IMesh> CMesh::clone() const
{
    CMesh *mesh = new CMesh();
    mesh->grab();
    mesh->m_unk_8 = m_unk_8;
    mesh->m_boundingBox = m_boundingBox;
    boost::intrusive_ptr<IMesh> result(mesh);
    mesh->drop();
    return result;
}
}
}

namespace glitch {
namespace scene {
void CMesh::addMeshBuffer(const boost::intrusive_ptr<CMeshBuffer> &meshBuffer, const boost::intrusive_ptr<video::CMaterial> &material,
                          const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (meshBuffer)
        m_unk_8.push_back(SBuffer(meshBuffer, material, attributeMap));
}
}
}

namespace glitch {
namespace scene {
void CMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material,
                        const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (index < m_unk_8.size()) {
        SBuffer &buffer = m_unk_8[index];
        buffer.m_unk_4 = material;
        buffer.m_unk_8 = attributeMap;
    }
}
}
}

namespace glitch {
namespace scene {
void CMesh::setBoundingBox(const core::aabbox3df &box)
{
    m_boundingBox = box;
}
}
}

namespace glitch {
namespace scene {
void CMesh::recalculateBoundingBox()
{
    if (m_unk_8.size()) {
        bool isFirst = true;
        for (std::vector<SBuffer, core::SAllocator<SBuffer> >::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it) {
            const CMeshBuffer *meshBuffer = it->m_referenceCounted.get();
            const unsigned int vertexEnd = meshBuffer->m_primitiveStream.m_unk_10;
            const unsigned int vertexStart = meshBuffer->m_primitiveStream.m_unk_C;
            const video::CVertexStreams *vertexStreams = meshBuffer->m_unk_8.get();
            core::aabbox3df box;
            vertexStreams->computeBoundingBox(vertexStart, vertexEnd, box);
            if (isFirst)
                m_boundingBox = box;
            else
                m_boundingBox.addInternalBox(box);
            isFirst = false;
        }
    } else {
        m_boundingBox.reset(0.0f, 0.0f, 0.0f);
    }
}
}
}

namespace glitch {
namespace scene {
boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_unk_8;
}
}
}

namespace glitch {
namespace scene {
unsigned int CMesh::getMeshBufferCount() const
{
    return m_unk_8.size();
}
}
}

namespace glitch {
namespace scene {
boost::intrusive_ptr<CMeshBuffer> CMesh::getMeshBuffer(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_referenceCounted;
}
}
}

namespace glitch {
namespace scene {
CMesh::~CMesh()
{
}
}
}

namespace glitch {
namespace scene {
boost::intrusive_ptr<video::CMaterial> CMesh::getMaterial(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_unk_4;
}
}
}

namespace glitch {
namespace scene {
const core::aabbox3df &CMesh::getBoundingBox() const
{
    return m_boundingBox;
}
}
}

// place unknown
namespace glitch {
namespace scene {
CMesh::CMesh()
{
}
}
}
