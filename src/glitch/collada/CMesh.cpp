// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CMesh.h"
#include "glitch/collada/SBufferConfig.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/SMesh.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace collada {

inline const core::vector3df &toVector(const float *values)
{
    return *reinterpret_cast<const core::vector3df *>(values);
}

CMesh::CMesh(const CColladaDatabase &database, video::IVideoDriver *driver, const SGeometry &geometry, const SBufferConfig &vertexConfig, const SBufferConfig &indexConfig, bool isShared)
    : IMesh(database)
{
    m_id = geometry.m_unk_0;
    const int count = geometry.m_mesh->m_primitivesCount;
    m_unk_18.reserve(count);
    for (int i = 0; i != count; ++i) {
        SMesh &mesh = *geometry.m_mesh;
        boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer(isShared && mesh.m_primitives[i].m_meshBuffer
            ? mesh.m_primitives[i].m_meshBuffer.get()
            : new scene::CMeshBuffer(driver, mesh, i, vertexConfig, indexConfig));
        m_unk_18.push_back(SBuffer(meshBuffer));
        if (isShared && !mesh.m_primitives[i].m_meshBuffer)
            mesh.m_primitives[i].m_meshBuffer = meshBuffer;
    }
    const SMesh &mesh = *geometry.m_mesh;
    const core::vector3df minEdge = toVector(mesh.m_minEdge);
    const core::vector3df maxEdge = toVector(mesh.m_maxEdge);
    m_boundingBox = core::aabbox3df(minEdge, maxEdge);
}

boost::intrusive_ptr<scene::IMesh> CMesh::clone() const
{
    return new CMesh(*this);
}

CMesh::CMesh(const CMesh &other)
    : IMesh(other.m_colladaDatabase), m_unk_18(other.m_unk_18), m_boundingBox(other.m_boundingBox)
{
}

CMesh::~CMesh()
{
}

void CMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material, const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (index < m_unk_18.size()) {
        SBuffer &buffer = m_unk_18[index];
        buffer.m_unk_4 = material;
        buffer.m_unk_8 = attributeMap;
    }
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    if (index < m_unk_18.size())
        return m_unk_18[index].m_unk_8;
    return 0;
}

unsigned int CMesh::getMeshBufferCount() const
{
    return m_unk_18.size();
}

boost::intrusive_ptr<scene::CMeshBuffer> CMesh::getMeshBuffer(unsigned int index) const
{
    if (index < m_unk_18.size())
        return m_unk_18[index].m_referenceCounted;
    return 0;
}

boost::intrusive_ptr<video::CMaterial> CMesh::getMaterial(unsigned int index) const
{
    if (index < m_unk_18.size())
        return m_unk_18[index].m_unk_4;
    return 0;
}

void CMesh::setBoundingBox(const core::aabbox3df &box)
{
    m_boundingBox = box;
}

const core::aabbox3df &CMesh::getBoundingBox() const
{
    return m_boundingBox;
}

int CMesh::getType() const
{
    return 0;
}

}
}
