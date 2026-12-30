#include "glitch/IReferenceCounted.h"
#include "glitch/scene/CMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace scene {

boost::intrusive_ptr<IMesh> createCylinderMesh(
    unsigned int,
    video::IVideoDriver *,
    float,
    float,
    unsigned int,
    const video::SColor &,
    bool,
    float);

boost::intrusive_ptr<IMesh> createConeMesh(
    unsigned int,
    video::IVideoDriver *,
    float,
    float,
    unsigned int,
    const video::SColor &,
    const video::SColor &,
    float);

namespace {
struct LocalMapBuffer {
    video::SVertexStream *stream;
    unsigned char *ptr;

    LocalMapBuffer(video::SVertexStream &s, video::E_BUFFER_MAP_ACCESS access)
        : stream(&s)
        , ptr(const_cast<unsigned char *>(reinterpret_cast<const unsigned char *>(s.m_unk_0.get()->map(access))) + s.m_unk_4)
    {
    }

    ~LocalMapBuffer()
    {
        if (ptr) {
            stream->m_unk_0.get()->unmap();
            stream = 0;
            ptr = 0;
        }
    }
};
}

boost::intrusive_ptr<IMesh> createArrowMesh(
    unsigned int flags,
    video::IVideoDriver *driver,
    unsigned int tesselationCylinder,
    unsigned int tesselationCone,
    float height,
    float cylinderHeight,
    float widthCylinder,
    float widthCone,
    video::SColor colorCylinder,
    video::SColor colorCone)
{
    boost::intrusive_ptr<CMesh> mesh = static_cast<CMesh *>(
        createCylinderMesh(
            flags, driver, widthCylinder, cylinderHeight, tesselationCylinder, colorCylinder, false, 0.0f).get());

    boost::intrusive_ptr<IMesh> coneMesh = createConeMesh(
        flags, driver, widthCone, height - cylinderHeight, tesselationCone, colorCone, colorCylinder, 0.0f);

    for (unsigned int i = 0; i < coneMesh.get()->getMeshBufferCount(); ++i) {
        boost::intrusive_ptr<IReferenceCounted> rawBuf = coneMesh.get()->getMeshBuffer(i);
        boost::intrusive_ptr<CMeshBuffer> &buf = reinterpret_cast<boost::intrusive_ptr<CMeshBuffer> &>(rawBuf);
        video::SVertexStream &stream = buf.get()->m_unk_8.get()->m_unk_14;
        LocalMapBuffer map(stream, video::EBMA_3);

        for (unsigned int j = 0; j < boost::intrusive_ptr<video::CVertexStreams>(buf.get()->m_unk_8).get()->m_data; ++j) {
            float *pos = reinterpret_cast<float *>(map.ptr + j * stream.m_unk_E);
            pos[1] += cylinderHeight;
        }

        boost::intrusive_ptr<video::CMaterial> mat;
        boost::intrusive_ptr<video::CMaterialVertexAttributeMap> attrMap;
        mesh.get()->addMeshBuffer(buf, mat, attrMap);
    }

    return boost::intrusive_ptr<IMesh>(mesh.get());
}

}}
