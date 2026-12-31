// glitch/collada/CGlitchNewParticleSystemSceneNode.cpp
#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"

#include "globals.h"
#include "glitch/core/SSharedString.h"
#include "glitch/collada/CAnimationBlock.h"
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/SAnimationBlockSearchKey.h"
#include "glitch/collada/SGNPSEmitter.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/particle_system/CForceSceneNode.h"
#include "glitch/ps/PSManager.h"
#include "glitch/ps/gnps_templates.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/IMaterialParameters.h"

namespace glitch { namespace ps {

inline PRenderData::~PRenderData()
{
}

// room for the vertices of a mesh, in the vertex buffer that is there already
void PRenderData::setRenderDataInfo(scene::CMeshBuffer *mesh, video::IVideoDriver *)
{
    boost::intrusive_ptr<video::IBuffer> buffer;
    if (m_vertexStreams)
        buffer = m_vertexStreams->getStreams()[0].m_unk_0;
    const unsigned int attributes = mesh->m_unk_8->getActiveAttributeMask();
    if (!m_vertexStreams || (attributes & ~m_vertexStreams->m_unk_4))
        m_vertexStreams = video::CVertexStreams::allocate(attributes);
    const unsigned short stride = m_vertexStreams->setupStreams(buffer, attributes);
    m_unk_1C = mesh->getVertexCount() * stride;
}

}
namespace collada {
typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > CMaterialParameters;
const video::E_BUFFER_TYPE VERTEX_BUFFER = static_cast<video::E_BUFFER_TYPE>(0);
const video::E_BUFFER_TYPE INDEX_BUFFER = static_cast<video::E_BUFFER_TYPE>(1);
const video::E_TRANSFORMATION_STATE WORLD_TRANSFORMATION = static_cast<video::E_TRANSFORMATION_STATE>(1);
const video::E_SHADER_PARAMETER_TYPE DIFFUSE_COLOR = static_cast<video::E_SHADER_PARAMETER_TYPE>(6);
const scene::E_SCENE_NODE_TYPE PARTICLE_SYSTEM_NODE = static_cast<scene::E_SCENE_NODE_TYPE>(0x67656164);
const scene::E_SCENE_NODE_TYPE FORCE_NODE = static_cast<scene::E_SCENE_NODE_TYPE>(0x66656164);

enum {
    BILLBOARD_INDICES = 0x60003, // what the index buffer holds
    INDICES_PER_BILLBOARD = 6,
    VERTICES_PER_BILLBOARD = 4,
    PROCESS_BUFFER_FAILED = 4
};

// the start of a COLLADA file in memory
struct SFileHeader {
    struct SContents {
        int m_unk_0;
        int m_unk_4; // not 0: the animations are not streamed
    };

    int m_unk_0[8];
    const SContents *m_contents; // +0x20
};

inline const char *getText(const core::detail::SSharedStringHeapEntry::SData *text)
{
    return text ? reinterpret_cast<const char *>(&text->m_unk_4) : 0;
}

inline const boost::intrusive_ptr<video::CMaterialRenderer> &getRenderer(const video::CMaterial &material)
{
    return material.m_unk_4;
}

// 16-bit indices that are written into a buffer
struct CIndexWriter {
    FORCE_INLINE CIndexWriter(video::IBuffer *buffer)
        : m_buffer(buffer), m_indices(reinterpret_cast<unsigned short *>(const_cast<Vertex *>(buffer->map(video::EBMA_4)))) {}
    FORCE_INLINE ~CIndexWriter()
    {
        if (m_indices)
            m_buffer->unmap();
    }

    video::IBuffer *m_buffer;
    unsigned short *m_indices;
};

inline boost::intrusive_ptr<video::CVertexStreams> share(const boost::intrusive_ptr<video::CVertexStreams> &streams)
{
    return streams;
}

boost::intrusive_ptr<scene::CMeshBuffer> CGlitchNewParticleSystemSceneNode::BillboardMeshBuffer;
boost::intrusive_ptr<video::IBuffer> CGlitchNewParticleSystemSceneNode::OutBillboardIndexBuffer;
int CGlitchNewParticleSystemSceneNode::BillboardMaxParticles = 0;

const core::aabbox3df &CGlitchNewParticleSystemSceneNode::getBoundingBox() const
{
    static core::aabbox3df bbox;
    core::vector3df origin(0.0f, 0.0f, 0.0f);
    m_absoluteTransformation.transformVect(origin);
    const core::vector3df minEdge = m_transformedBoundingBox->MinEdge;
    const core::vector3df maxEdge = m_transformedBoundingBox->MaxEdge;
    bbox.MaxEdge = maxEdge - origin;
    bbox.MinEdge = minEdge - origin;
    return bbox;
}

const core::aabbox3df &CGlitchNewParticleSystemSceneNode::getTransformedBoundingBox() const
{
    return *m_transformedBoundingBox;
}

void CGlitchNewParticleSystemSceneNode::initParticleSystem(video::IVideoDriver *driver, bool isBillboard)
{
    m_unk_160 = ps::PSManager::getInstance().createGNPSSystem(isBillboard);

    m_unk_160->setParameter("EmitterType", m_sgnpsEmitter->m_unk_8);
    switch (m_sgnpsEmitter->m_unk_8) {
    case 0:
        m_unk_160->setParameter("RadiusLength", m_sgnpsEmitter->m_unk_C[0]);
        m_unk_160->setParameter("Width", m_sgnpsEmitter->m_unk_C[1]);
        m_unk_160->setParameter("Height", m_sgnpsEmitter->m_unk_C[2]);
        break;
    case 1:
        m_unk_160->setParameter("RadiusLength", m_sgnpsEmitter->m_unk_C[0]);
        break;
    case 2:
        m_unk_160->setParameter("RadiusLength", m_sgnpsEmitter->m_unk_C[0]);
        m_unk_160->setParameter("Height", m_sgnpsEmitter->m_unk_C[1]);
        break;
    }

    m_unk_160->setParameter("BirthRate", m_sgnpsEmitter->m_unk_10);
    m_unk_160->setParameter("BirthRateVariation", m_sgnpsEmitter->m_unk_14);
    m_unk_160->setParameter("MaxParticles", m_sgnpsEmitter->m_unk_18);
    m_unk_160->setParameter("MaxParticlesVariation", m_sgnpsEmitter->m_unk_1C);
    m_unk_160->setParameter("Life", m_sgnpsEmitter->m_unk_20);
    m_unk_160->setParameter("LifeVariation", m_sgnpsEmitter->m_unk_24);
    m_unk_160->setParameter("TargetSize", m_sgnpsEmitter->m_unk_30);
    m_unk_160->setParameter("SizeVariation", m_sgnpsEmitter->m_unk_34);
    m_unk_160->setParameter("SizeScaleOverLife", m_sgnpsEmitter->m_unk_3C);
    if (!m_sgnpsEmitter->m_unk_3C)
        m_unk_160->setParameter("SizeScale", m_sgnpsEmitter->m_unk_38);
    m_unk_160->setParameter("Speed", m_sgnpsEmitter->m_unk_40);
    m_unk_160->setParameter("SpeedVariation", m_sgnpsEmitter->m_unk_44);
    m_unk_160->setParameter("SpeedScaleOverLife", m_sgnpsEmitter->m_unk_4C);
    if (!m_sgnpsEmitter->m_unk_4C)
        m_unk_160->setParameter("SpeedScale", m_sgnpsEmitter->m_unk_48);
    m_unk_160->setParameter("Direction", m_sgnpsEmitter->m_unk_50);
    m_unk_160->setParameter("DirectionVariation", m_sgnpsEmitter->m_unk_5C);
    m_unk_160->setParameter("StartAngleType", m_sgnpsEmitter->m_unk_68);
    m_unk_160->setParameter("SpinPhase", m_sgnpsEmitter->m_unk_6C);
    m_unk_160->setParameter("SpinPhaseVariation", m_sgnpsEmitter->m_unk_70);
    m_unk_160->setParameter("SpinKeepAlignedToMotion", m_sgnpsEmitter->m_unk_69);
    m_unk_160->setParameter("SpinTime", m_sgnpsEmitter->m_unk_74);
    m_unk_160->setParameter("SpinVariation", m_sgnpsEmitter->m_unk_78);
    m_unk_160->setParameter("SpinScaleOverLife", m_sgnpsEmitter->m_unk_80);
    if (!m_sgnpsEmitter->m_unk_80)
        m_unk_160->setParameter("SpinScale", m_sgnpsEmitter->m_unk_7C);
    m_unk_160->setParameter("SpinPivotPoint", m_sgnpsEmitter->m_unk_A4);
    m_unk_160->setParameter("SpinAxisType", m_sgnpsEmitter->m_unk_84);
    m_unk_160->setParameter("SpinAxis", m_sgnpsEmitter->m_unk_88);
    m_unk_160->setParameter("SpinAxisVariation", m_sgnpsEmitter->m_unk_94);
    m_unk_160->setParameter("MotionRandom", m_sgnpsEmitter->m_unk_B4);
    m_unk_160->setParameter("MotionRandomVariation", m_sgnpsEmitter->m_unk_B8);
    m_unk_160->setParameter("MotionRandomScaleOverLife", m_sgnpsEmitter->m_unk_C0);
    if (!m_sgnpsEmitter->m_unk_C0)
        m_unk_160->setParameter("MotionRandomScale", m_sgnpsEmitter->m_unk_BC);
    m_unk_160->setParameter("TextureSubDiviseH", m_sgnpsEmitter->m_unk_C4);
    m_unk_160->setParameter("TextureSubDiviseV", m_sgnpsEmitter->m_unk_C4);
    m_unk_160->setParameter("TextureSubDiviseRandomPick", m_sgnpsEmitter->m_unk_C6);

    m_unk_16C = isBillboard;
    m_videoDriver = driver;
    if (isBillboard) {
        if (!BillboardMeshBuffer) {
            static unsigned short indices[INDICES_PER_BILLBOARD] = { 0, 1, 2, 0, 2, 3 };
            {
                boost::intrusive_ptr<video::IBuffer> indexBuffer = driver->createBuffer(INDEX_BUFFER, video::EBU_4, sizeof(indices), indices, false);
                BillboardMeshBuffer = new scene::CMeshBuffer(BILLBOARD_INDICES,
                    video::CPrimitiveStream(indexBuffer, 0, INDICES_PER_BILLBOARD, 0, VERTICES_PER_BILLBOARD, 1, 6), false);
            }

            video::CVertexStreams *streams = BillboardMeshBuffer->m_unk_8.get();
            boost::intrusive_ptr<video::IBuffer> vertexBuffer = driver->createBuffer(VERTEX_BUFFER, video::EBU_4, 0, 0, true);
            const unsigned short stride = streams->setupStreams(vertexBuffer, 0xffffffff);
            const unsigned int size = stride * VERTICES_PER_BILLBOARD;
            vertexBuffer->reset(size, new char[size], true);

            video::SVertexStream::SMapBuffer<core::vector2df> texCoords(streams->getStreams()[1], video::EBMA_4);
            texCoords[0] = core::vector2df(0.0f, 0.0f);
            texCoords[1] = core::vector2df(0.0f, 1.0f);
            texCoords[2] = core::vector2df(1.0f, 1.0f);
            texCoords[3] = core::vector2df(1.0f, 0.0f);
            streams->m_data = VERTICES_PER_BILLBOARD;
        }
        m_referenceCounted = BillboardMeshBuffer;

        if (m_sgnpsEmitter->m_unk_18 > BillboardMaxParticles) {
            if (!OutBillboardIndexBuffer)
                OutBillboardIndexBuffer = m_videoDriver->createBuffer(INDEX_BUFFER, video::EBU_4, 0, 0, true);
            BillboardMaxParticles = m_sgnpsEmitter->m_unk_18;

            boost::intrusive_ptr<video::IBuffer> target;
            video::CPrimitiveStream::SMapBuffer<const unsigned short> from(m_referenceCounted->m_primitiveStream, video::EBRMA_1);
            const unsigned int indexCount = m_referenceCounted->m_primitiveStream.m_unk_8;
            const unsigned int particleCount = BillboardMaxParticles;
            target = OutBillboardIndexBuffer;
            const unsigned int size = sizeof(unsigned short) * indexCount * particleCount;
            if (size > target->m_unk_C)
                target->reset(size, ps::PS_NEW(size), true);
            CIndexWriter to(target.get());
            unsigned short *out = to.m_indices;
            for (int i = 0; i < BillboardMaxParticles; ++i, out += INDICES_PER_BILLBOARD) {
                const int first = i * VERTICES_PER_BILLBOARD;
                out[0] = first + from.m_unk_4[0];
                out[1] = first + from.m_unk_4[1];
                out[2] = first + from.m_unk_4[2];
                out[3] = first + from.m_unk_4[3];
                out[4] = first + from.m_unk_4[4];
                out[5] = first + from.m_unk_4[5];
            }
        }
        m_unk_160->setParameter("OutIndexBuffer", OutBillboardIndexBuffer);
        m_unk_174 = BILLBOARD_INDICES;
    }

    m_unk_160->setParameter("RenderMesh", m_referenceCounted.get());
    m_unk_130 = static_cast<core::matrix4 *>(m_unk_160->getParameter("ViewMatrix"));
    m_unk_168 = static_cast<core::matrix4 *>(m_unk_160->getParameter("ViewRotMatrix"));
    m_transformedBoundingBox = static_cast<core::aabbox3df *>(m_unk_160->getParameter("BBox"));
    m_unk_160->m_worldMatrixPtr = &m_absoluteTransformation;
}

void CGlitchNewParticleSystemSceneNode::render(void *)
{
    video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver)
        return;

    if (scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode)
        *m_unk_130 = camera->getViewFrustum().m_matrices[glitch::scene::SViewFrustum::MATRIX_VIEW];
    else
        *m_unk_130 = core::matrix4();

    if (m_unk_160->m_unk_54) {
        core::matrix4 world;
        world.setTranslation(m_unk_160->getWorldMatrixPtr()->getTranslation());
        driver->setTransform(WORLD_TRANSFORMATION, world);
    } else {
        driver->setTransform(WORLD_TRANSFORMATION, core::IdentityMatrix);
    }

    const unsigned int vertexCount = boost::intrusive_ptr<video::CVertexStreams>(m_referenceCounted->m_unk_8)->m_data;
    const unsigned int totalCount = m_unk_160->m_unk_24.size() * vertexCount;
    if (driver->getProcessBuffer(video::EPBT_0, 0, totalCount, m_unk_174, share(m_unk_160->getRenderVertexStreams()), 0, false) != PROCESS_BUFFER_FAILED)
        return;
    m_unk_160->getRenderVertexStreams()->updateStates(false);

    const ps::PRenderData *renderData = m_unk_160->getRenderData(0);
    if (m_unk_160->hasColorAnimationTrack()) {
        video::SColor white(255, 255, 255, 255);
        const unsigned short colorId = m_unk_15C;
        reinterpret_cast<CMaterialParameters *>(getMaterial(0).get())->setParameterCvt(colorId, 0, white);
    }
    driver->setMaterial(getMaterial(0), static_cast<const boost::intrusive_ptr<video::CVertexAttributeMap> *>(0));
    driver->draw(renderData->m_vertexStreams, renderData->m_primitiveStream, 0);
    driver->releaseProcessBuffer(video::EPBT_0, share(m_unk_160->getRenderVertexStreams()), 0, m_unk_174, 0);
}

void CGlitchNewParticleSystemSceneNode::deleteSharedBuffer()
{
    OutBillboardIndexBuffer = 0;
    BillboardMeshBuffer = 0;
    BillboardMaxParticles = 0;
}

static inline const char *sharedStringText(const glitch::core::detail::SSharedStringHeapEntry::SData *d)
{
    return d ? reinterpret_cast<const char *>(&d->m_unk_4) : 0;
}

void CGlitchNewParticleSystemSceneNode::init()
{
    typedef std::vector<boost::intrusive_ptr<video::CMaterial>, core::SAllocator<boost::intrusive_ptr<video::CMaterial> > > MaterialList;
    for (MaterialList::iterator material = m_unk_140.begin(), end = m_unk_140.end(); material != end; ++material) {
        const char *name = getText((*material)->m_data);
        const unsigned short colorId = (*material)->m_unk_4->getParameterID(DIFFUSE_COLOR, 0);
        const video::SShaderParameterDef *color = (*material)->m_unk_4->getParameterDef(colorId);
        if (static_cast<const SFileHeader *>(m_colladaDatabase.m_resFile->m_file.m_unk_0)->m_contents->m_unk_4)
            continue;

        SAnimationBlockSearchKey key(m_colladaDatabase, 0, 0);
        boost::intrusive_ptr<CAnimationBlock> block;
        CAnimationStreamingManager::Instance[0]->getAnimationBlock(key, block);
        if (block)
            m_unk_160->setParameter("AnimationDatabase", reinterpret_cast<const SAnimationData *>(block->m_unk_14.m_unk_0->m_unk_C));

        SAnimation *colorTrack = 0;
        if (colorId != 0xffff)
            colorTrack = m_colladaDatabase.getAnimation(name, static_cast<SChannel::Type>(0x56), sharedStringText(color->m_data.get()));
        if (!colorTrack)
            colorTrack = m_colladaDatabase.getAnimation(name, static_cast<SChannel::Type>(0x19), static_cast<unsigned char>(0xff));
        if (!colorTrack)
            colorTrack = m_colladaDatabase.getAnimation(name, static_cast<SChannel::Type>(0x56), "__irrlicht_Diffuse_color");
        m_unk_160->setParameter("DiffuseColorTrack", colorTrack);

        SAnimation *textureTrack = m_colladaDatabase.getAnimation(name, static_cast<SChannel::Type>(0x100), static_cast<unsigned char>(0xff));
        m_unk_158 = textureTrack != 0;
        m_unk_160->setParameter("TextureTransformTrack", textureTrack);
    }

    const core::stringc name(m_sgnpsEmitter->m_unk_0);
    core::stringc trackName(name);
    if (SAnimation *track = m_colladaDatabase.getAnimation(trackName.append("_particle_size_scale").c_str()))
        m_unk_160->setParameter("SizeScale", track);
    trackName = name;
    if (SAnimation *track = m_colladaDatabase.getAnimation(trackName.append("_particle_speed_scale").c_str()))
        m_unk_160->setParameter("SpeedScale", track);
    trackName = name;
    if (SAnimation *track = m_colladaDatabase.getAnimation(trackName.append("_spin_scale").c_str()))
        m_unk_160->setParameter("SpinScale", track);
    trackName = name;
    if (SAnimation *track = m_colladaDatabase.getAnimation(trackName.append("_motion_random_scale").c_str()))
        m_unk_160->setParameter("MotionRandomScale", track);

    m_unk_15C = getRenderer(*getMaterial(0))->getParameterID(DIFFUSE_COLOR, 0);
    m_unk_160->setParameter("RenderMaterial", getMaterial(0));
    m_unk_160->init();
}

CGlitchNewParticleSystemSceneNode::~CGlitchNewParticleSystemSceneNode()
{
    delete m_unk_160;
}

void CGlitchNewParticleSystemSceneNode::setParticleMesh(boost::intrusive_ptr<scene::CMeshBuffer> mesh)
{
    m_referenceCounted = mesh;
    m_unk_160->setParameter("RenderMesh", m_referenceCounted.get());
}

void CGlitchNewParticleSystemSceneNode::onAnimate(unsigned int time)
{
    scene::ISceneNode::onAnimate(time);
    m_unk_12C = time;
    if (scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode)
        *m_unk_168 = camera->getViewFrustum().m_matrices[glitch::scene::SViewFrustum::MATRIX_VIEW];
    else
        *m_unk_168 = core::matrix4();
    m_unk_160->update(m_unk_12C / 1000.0f);
}

void CGlitchNewParticleSystemSceneNode::attach(scene::ISceneNode *root)
{
    const int count = m_unk_138->m_unk_0;
    m_unk_14C.reserve(count);
    m_unk_14C.resize(count);
    for (int i = 0; i < count; ++i) {
        // the names are references: "#name"
        scene::ISceneNode *node = root->getSceneNodeFromUID(m_unk_138->m_unk_4[i].m_unk_0 + 1);
        if (!node)
            continue;
        for (ChildList::iterator child = node->m_children.begin(), end = node->m_children.end(); child != end; ++child) {
            if (child->getType() == FORCE_NODE)
                static_cast<particle_system::CForceSceneNode *>(&*child)->bind(this);
        }
    }
}

void *CGlitchNewParticleSystemSceneNode::getParticleSystemParameter(const char *name)
{
    return m_unk_160->getParameter(name);
}

int CGlitchNewParticleSystemSceneNode::getParticleCount() const
{
    return m_unk_160->m_unk_24.size();
}

bool CGlitchNewParticleSystemSceneNode::onRegisterSceneNode()
{
    if (m_unk_160->m_unk_24.size())
        m_sceneManager->registerNodeForRendering(this, getMaterial(0), 0, static_cast<scene::E_SCENE_NODE_RENDER_PASS>(8), 0, 0x7fffffff);
    return true;
}

CGlitchNewParticleSystemSceneNode::CGlitchNewParticleSystemSceneNode(const CColladaDatabase &database, SGNPSEmitter &emitter, res::vector<res::String> *forces, CRootSceneNode *root)
    : IParticleSystemSceneNode(database, forces, root), m_sgnpsEmitter(&emitter)
{
    m_unk_124 = emitter.m_unk_3C != 0;
    m_unk_125 = emitter.m_unk_4C != 0;
    m_unk_126 = emitter.m_unk_80 != 0;
    m_unk_127 = emitter.m_unk_C0 != 0;
    collada::IObject::m_id = emitter.m_unk_0;
    m_rootSceneNode->addParticleSystem(this);
    setAutomaticCulling(scene::ECT_FRUSTUM_BOX);
}

scene::E_SCENE_NODE_TYPE CGlitchNewParticleSystemSceneNode::getType() const
{
    return PARTICLE_SYSTEM_NODE;
}

char *CGlitchNewParticleSystemSceneNode::getUID() const
{
    return const_cast<char *>(m_sgnpsEmitter->m_unk_0);
}

}}
