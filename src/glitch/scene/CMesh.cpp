// Mesh made of mesh buffers, each with a material.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"

namespace glitch { namespace scene {

CMesh::CMesh()
{
}

CMesh::~CMesh()
{
}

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

void CMesh::addMeshBuffer(const boost::intrusive_ptr<CMeshBuffer> &meshBuffer, const boost::intrusive_ptr<video::CMaterial> &material,
                          const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (meshBuffer)
        m_unk_8.push_back(SBuffer(meshBuffer, material, attributeMap));
}

void CMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material,
                        const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (index < m_unk_8.size()) {
        SBuffer &buffer = m_unk_8[index];
        buffer.m_unk_4 = material;
        buffer.m_unk_8 = attributeMap;
    }
}

void CMesh::setBoundingBox(const core::aabbox3df &box)
{
    m_boundingBox = box;
}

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

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_unk_8;
}

unsigned int CMesh::getMeshBufferCount() const
{
    return m_unk_8.size();
}

boost::intrusive_ptr<CMeshBuffer> CMesh::getMeshBuffer(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_referenceCounted;
}

boost::intrusive_ptr<video::CMaterial> CMesh::getMaterial(unsigned int index) const
{
    if (index >= m_unk_8.size())
        return 0;
    return m_unk_8[index].m_unk_4;
}

const core::aabbox3df &CMesh::getBoundingBox() const
{
    return m_boundingBox;
}

}}
