#include "glitch/scene/SAnimatedMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IMesh.h"

unsigned int glitch::scene::SAnimatedMesh::getFrameCount() const
{
    return (reinterpret_cast<int>(&*m_unk_20.end()) - reinterpret_cast<int>(&*m_unk_20.begin())) >> 2;
}

glitch::scene::E_ANIMATED_MESH_TYPE glitch::scene::SAnimatedMesh::getMeshType() const
{
    return static_cast<glitch::scene::E_ANIMATED_MESH_TYPE>(m_meshType);
}

const glitch::core::aabbox3df &glitch::scene::SAnimatedMesh::getBoundingBox() const
{
    return *&m_boundingBox;
}

unsigned int glitch::scene::SAnimatedMesh::getMeshBufferCount() const
{
    if (m_unk_20.begin() != m_unk_20.end())
        return m_unk_20.front()->getMeshBufferCount();
    return 0;
}

void glitch::scene::SAnimatedMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}

void glitch::scene::SAnimatedMesh::recalculateBoundingBox()
{
    m_boundingBox.reset(0.0f, 0.0f, 0.0f);

    if (m_unk_20.empty())
        return;

    m_boundingBox = m_unk_20[0]->getBoundingBox();
    for (unsigned int i = 1; i < m_unk_20.size(); ++i)
        m_boundingBox.addInternalBox(m_unk_20[i]->getBoundingBox());
}

boost::intrusive_ptr<glitch::scene::CMeshBuffer> glitch::scene::SAnimatedMesh::getMeshBuffer(unsigned int index) const
{
    if (m_unk_20.empty())
        return 0;
    return m_unk_20[0]->getMeshBuffer(index);
}

boost::intrusive_ptr<glitch::scene::IMesh> glitch::scene::SAnimatedMesh::getMesh(int frame, int, int, int)
{
    if (m_unk_20.end() == m_unk_20.begin())
        return 0;
    return m_unk_20[frame];
}

boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> glitch::scene::SAnimatedMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    if (m_unk_20.empty())
        return 0;
    return m_unk_20[0]->getMaterialVertexAttributeMap(index);
}

boost::intrusive_ptr<glitch::video::CMaterial> glitch::scene::SAnimatedMesh::getMaterial(unsigned int index) const
{
    if (m_unk_20.empty())
        return 0;
    return m_unk_20[0]->getMaterial(index);
}

void glitch::scene::SAnimatedMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<glitch::video::CMaterial> &material, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (!m_unk_20.empty())
        m_unk_20[0]->setMaterial(index, material, attributeMap);
}

glitch::scene::SAnimatedMesh::SAnimatedMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &mesh, glitch::scene::E_ANIMATED_MESH_TYPE type)
    : m_meshType(type)
{
    if (mesh)
        m_unk_20.push_back(mesh);
    recalculateBoundingBox();
}

boost::intrusive_ptr<glitch::scene::IMesh> glitch::scene::SAnimatedMesh::clone() const
{
    boost::intrusive_ptr<glitch::scene::IMesh> copy(new SAnimatedMesh(0, getMeshType()));
    SAnimatedMesh &mesh = static_cast<SAnimatedMesh &>(*copy);
    mesh.m_boundingBox = m_boundingBox;
    mesh.m_unk_20 = m_unk_20;
    return copy;
}

glitch::scene::SAnimatedMesh::~SAnimatedMesh() {}
