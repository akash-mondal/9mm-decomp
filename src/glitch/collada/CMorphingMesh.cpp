// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/SController.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/video/SVertexStreamData.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace collada {
namespace {

const unsigned int ATTRIBUTE_POSITION = 1;
const unsigned int ATTRIBUTE_NORMAL = 0x20000;
// only these two are different for every morphed mesh, all others come from the mesh it is made from
const unsigned int MORPHED_ATTRIBUTES = ATTRIBUTE_NORMAL | ATTRIBUTE_POSITION;

const int PROCESS_BUFFER_IS_NEW = 4;

const float MIN_WEIGHT = 0.000001f;

inline unsigned int getMorphedAttributes(const video::CMaterial *material)
{
    return material->m_unk_4->getRenderPass(material->getTechnique(), 0).m_shader->m_unk_24 & MORPHED_ATTRIBUTES;
}

// the flags of the first 32 buffers of a mesh
inline unsigned int getBufferFlag(unsigned int index)
{
    return 1 << (index & 0x1f);
}

// the normals follow the position and the texture coordinates
inline unsigned char getNormalIndex(const video::CVertexStreams &streams)
{
    return streams.m_unk_C + 1;
}

inline unsigned int countVertices(const scene::CMeshBuffer &meshBuffer)
{
    return meshBuffer.getVertexStreams()->m_data;
}

}

CMorphingMesh::CMorphingMesh(const CColladaDatabase &database, video::IVideoDriver *driver, SController &controller, CRootSceneNode *root)
    : IMesh(database), m_unk_30(controller.m_morph), m_rootSceneNode(root), m_unk_3C(-1)
{
    m_id = controller.m_unk_4;
    instanciateMesh(driver, root);
}

void CMorphingMesh::releaseProcessBuffer(video::IVideoDriver *driver, unsigned int index)
{
    scene::CMeshBuffer *meshBuffer = getMeshBuffer(index).get();
    driver->releaseProcessBuffer(video::EPBT_0, meshBuffer->m_unk_8, meshBuffer->m_primitiveStream.m_unk_C, getMorphedAttributes(m_unk_18[index].m_unk_4.get()), 0);
    m_unk_14 &= ~getBufferFlag(index);
}

int CMorphingMesh::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, unsigned int index)
{
    int result = m_unk_24[0].m_referenceCounted->onPrepareBufferForRendering(step, driver, index);
    if (step == EPBS_0) {
        const unsigned int flag = getBufferFlag(index);
        const bool dirty = (m_unk_14 & flag) && (m_unk_3C & flag);
        if (dirty) {
            morph(index);
            m_unk_3C &= ~flag;
        } else {
            boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer = m_unk_18[index].m_referenceCounted;
            result = driver->getProcessBuffer(video::EPBT_1, getMorphedAttributes(m_unk_18[index].m_unk_4.get()), meshBuffer, false);
            if (result & PROCESS_BUFFER_IS_NEW) {
                morph(index);
            }
        }
    } else {
        boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer = m_unk_18[index].m_referenceCounted;
        result = driver->getProcessBuffer(video::EPBT_0, getMorphedAttributes(m_unk_18[index].m_unk_4.get()), meshBuffer, false);
        if (result & PROCESS_BUFFER_IS_NEW) {
            m_unk_14 |= getBufferFlag(index);
            morph(index);
        }
    }
    return result;
}

void CMorphingMesh::morph(unsigned int index)
{
    const scene::CMeshBuffer *meshBuffer = m_unk_24[0].m_referenceCounted->getMeshBuffer(index).get();
    const unsigned int firstVertex = meshBuffer->m_primitiveStream.m_unk_C;
    const unsigned int targetCount = m_unk_24.size();
    const unsigned int vertexCount = meshBuffer->m_primitiveStream.m_unk_10 - firstVertex;

    m_unk_24[0].m_unk_4 = 1.0f;
    if (!m_unk_30->m_isRelative) {
        for (unsigned int i = 1; i < targetCount; ++i) {
            m_unk_24[0].m_unk_4 -= m_unk_24[i].m_unk_4;
        }
    }

    unsigned int target = 0;
    for (; target != targetCount; ++target) {
        if (!(__builtin_fabsf(m_unk_24[target].m_unk_4) <= MIN_WEIGHT)) {
            break;
        }
    }

    video::CVertexStreams *source = m_unk_24[target].m_referenceCounted->getMeshBuffer(index)->m_unk_8.get();
    const video::SVertexStream *sourceStreams = source->getStreams();
    video::SVertexStream::SMapBuffer<const core::vector3df> sourcePositions(sourceStreams[0], video::EBRMA_1);
    const unsigned short sourceStride = sourceStreams[0].m_unk_E;

    meshBuffer = getMeshBuffer(index).get();
    video::CVertexStreams *destination = meshBuffer->m_unk_8.get();
    video::SVertexStream *streams = destination->getStreams();
    video::SVertexStream::SMapBuffer<core::vector3df> positions(streams[0], video::EBMA_4);
    const unsigned int stride = streams[0].m_unk_E;
    core::vector3df *firstPosition = &positions[firstVertex];
    video::SVertexStream::SMapBuffer<core::vector3df> normals;
    core::vector3df *firstNormal;
    setWeightedVertex(firstPosition, stride, &sourcePositions[firstVertex], sourceStride, m_unk_24[target].m_unk_4, vertexCount);

    if (source->m_unk_4 & destination->m_unk_4 & ATTRIBUTE_NORMAL) {
        video::SVertexStream &destinationNormal = streams[getNormalIndex(*destination)];
        const video::SVertexStream &normalStream = sourceStreams[getNormalIndex(*source)];
        if (destinationNormal.m_unk_0 && normalStream.m_unk_0) {
            normals.reset(destinationNormal, video::EBMA_4);
            firstNormal = &normals[firstVertex];
            video::SVertexStream::SMapBuffer<const core::vector3df> sourceNormals(normalStream, video::EBRMA_1);
            setWeightedVertex(firstNormal, stride, &sourceNormals[firstVertex], normalStream.m_unk_E, m_unk_24[target].m_unk_4, vertexCount);
        } else {
            firstNormal = 0;
        }
    } else {
        firstNormal = 0;
    }

    for (unsigned int i = target + 1; i < targetCount; ++i) {
        if (m_unk_24[i].m_unk_4 != 0.0f) {
            source = m_unk_24[i].m_referenceCounted->getMeshBuffer(index)->m_unk_8.get();
            sourceStreams = source->getStreams();
            sourcePositions.reset(sourceStreams[0], video::EBRMA_1);
            addWeightedVertex(firstPosition, stride, &sourcePositions[firstVertex], sourceStreams[0].m_unk_E, m_unk_24[i].m_unk_4, vertexCount);
            if (firstNormal && (source->m_unk_4 & ATTRIBUTE_NORMAL)) {
                const video::SVertexStream &normalStream = sourceStreams[getNormalIndex(*source)];
                if (normalStream.m_unk_0) {
                    video::SVertexStream::SMapBuffer<const core::vector3df> sourceNormals(normalStream, video::EBRMA_1);
                    addWeightedVertex(firstNormal, stride, &sourceNormals[firstVertex], normalStream.m_unk_E, m_unk_24[i].m_unk_4, vertexCount);
                }
            }
        }
    }
}

void CMorphingMesh::init(video::IVideoDriver *driver, bool isStatic)
{
    m_unk_24[0].m_referenceCounted->init(driver, isStatic);
    unsigned int i = 0;
    const unsigned int count = m_unk_24[0].m_referenceCounted->getMeshBufferCount();
    for (; i != count; ++i) {
        const scene::CMeshBuffer *source = m_unk_24[0].m_referenceCounted->getMeshBuffer(i).get();
        scene::CMeshBuffer *meshBuffer = m_unk_18[i].m_referenceCounted.get();
        if (!meshBuffer) {
            meshBuffer = new scene::CMeshBuffer(source->m_unk_8->m_unk_4, source->m_primitiveStream, true);
            m_unk_18[i].m_referenceCounted = meshBuffer;
        }
        video::CVertexStreams *streams = meshBuffer->m_unk_8.get();
        streams->m_data = countVertices(*source);
        streams->setStreams(source->m_unk_8, ~MORPHED_ATTRIBUTES, 0, true);
        streams->setStream(streams->getStreams(), video::SVertexStreamData(0, 0, video::EVAVT_6, 3, 0), true);
        if (streams->m_unk_4 & ATTRIBUTE_NORMAL) {
            streams->setStream(streams->getStreams() + streams->m_unk_C + 1, video::SVertexStreamData(0, 0, video::EVAVT_6, 3, 0), true);
        }

        if (isStatic) {
            m_unk_14 &= ~getBufferFlag(i);
        } else {
            driver->getProcessBuffer(video::EPBT_1, MORPHED_ATTRIBUTES, meshBuffer, true);
            m_unk_14 |= getBufferFlag(i);
        }
    }
}

void CMorphingMesh::instanciateMesh(video::IVideoDriver *driver, CRootSceneNode *root)
{
    const char *name = m_unk_30->m_unk_0 + 1;
    m_unk_24.reserve(m_unk_30->m_targetCount + 1);

    boost::intrusive_ptr<IMesh> mesh;
    mesh = m_colladaDatabase.constructGeometry(driver, name);
    if (mesh.get() == 0) {
        mesh = m_colladaDatabase.constructController(driver, name, root);
    }
    m_unk_24.push_back(STarget(mesh, 1.0f));

    for (int i = 0, count = m_unk_30->m_targetCount; i < count; ++i) {
        boost::intrusive_ptr<IMesh> target;
        target = m_colladaDatabase.constructGeometry(driver, m_unk_30->m_targets[i]);
        m_unk_24.push_back(STarget(target, m_unk_30->m_weights[i]));
    }

    m_unk_18.resize(m_unk_24[0].m_referenceCounted->getMeshBufferCount());
}

CMorphingMesh::~CMorphingMesh()
{
    m_rootSceneNode->removeMorphingMesh(this);
    m_unk_18.clear();
}

void CMorphingMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material,
                                const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    m_unk_24[0].m_referenceCounted->setMaterial(index, material, attributeMap);
    m_unk_18[index].m_unk_4 = material;
    m_unk_18[index].m_unk_8 = attributeMap;
}

boost::intrusive_ptr<scene::CMeshBuffer> CMorphingMesh::getMeshBuffer(unsigned int index) const
{
    return m_unk_18[index].m_referenceCounted;
}

boost::intrusive_ptr<video::CMaterial> CMorphingMesh::getMaterial(unsigned int index) const
{
    return m_unk_18[index].m_unk_4;
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CMorphingMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    return m_unk_18[index].m_unk_8;
}

unsigned int CMorphingMesh::getMeshBufferCount() const
{
    return m_unk_24[0].m_referenceCounted->getMeshBufferCount();
}

const core::aabbox3df &CMorphingMesh::getBoundingBox() const
{
    return m_unk_24[0].m_referenceCounted->getBoundingBox();
}

boost::intrusive_ptr<scene::IMesh> CMorphingMesh::clone() const
{
    return 0;
}

void CMorphingMesh::setBoundingBox(const core::aabbox3df &)
{
}

int CMorphingMesh::getType() const
{
    return 1;
}

CMorphingMesh::SBuffer &CMorphingMesh::SBuffer::operator=(const SBuffer &other)
{
    m_referenceCounted = other.m_referenceCounted;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    return *this;
}

}
}
