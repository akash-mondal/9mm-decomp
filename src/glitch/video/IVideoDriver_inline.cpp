// The small members of the driver that the original has in its header.
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/scene/CMeshBuffer.h"

namespace glitch { namespace video {

void IVideoDriver::setMaterial(const boost::intrusive_ptr<CMaterial> &material, const boost::intrusive_ptr<CVertexAttributeMap> *attributeMap)
{
    setMaterial(material, material ? material->getTechnique() : 0xff, attributeMap);
}

void IVideoDriver::setMaterial(const boost::intrusive_ptr<CMaterial> &material, const boost::intrusive_ptr<const CMaterialVertexAttributeMap> &attributeMap)
{
    const unsigned char technique = material->getTechnique();
    setMaterial(material, technique, attributeMap && material ? &attributeMap->get(technique, 0) : 0);
}

void IVideoDriver::drawMeshBuffer(const boost::intrusive_ptr<const scene::CMeshBuffer> &meshBuffer)
{
    if (meshBuffer)
        draw(meshBuffer->getVertexStreams(), meshBuffer->m_primitiveStream, const_cast<CDriverBinding **>(&meshBuffer->m_unk_24), meshBuffer);
}

void IVideoDriver::draw(const boost::intrusive_ptr<const CVertexStreams> &vertexStreams, const CPrimitiveStream &primitiveStream, CDriverBinding **binding)
{
    const boost::intrusive_ptr<const scene::CMeshBuffer> &none = boost::intrusive_ptr<const scene::CMeshBuffer>();
    draw(vertexStreams, primitiveStream, binding, none);
}

void IVideoDriver::setViewport(const core::recti &viewport)
{
    m_unk_A0.back()->setViewport(viewport);
}

}}
