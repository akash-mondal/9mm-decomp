#include "game/CBulletSceneNode.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SVertexStreamData.h"

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>
> CMaterialParameters;

static inline CMaterialParameters *GetParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    return reinterpret_cast<CMaterialParameters *>(material.get());
}

static inline glitch::core::vector3df Cross(const glitch::core::vector3df &a, const glitch::core::vector3df &b)
{
    return glitch::core::vector3df(a.Y * b.Z - a.Z * b.Y, a.Z * b.X - a.X * b.Z, a.X * b.Y - a.Y * b.X);
}

const glitch::core::aabbox3df &CBulletSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

glitch::scene::E_SCENE_NODE_TYPE CBulletSceneNode::getType() const
{
    return glitch::scene::ESNT_BULLET;
}

// One corner of the bullet's two crossed quads
struct BulletVertex
{
    glitch::core::vector3df position;
    float unused[3];
};

void CBulletSceneNode::render(void *)
{
    glitch::core::vector3df camPos = m_sceneManager->m_cameraSceneNode->getAbsolutePosition();
    glitch::core::vector3df myPos = getAbsolutePosition();
    glitch::core::vector3df toCamera = (myPos - camPos).normalize();
    glitch::core::vector3df side = toCamera.crossProduct(m_unk_150).normalize();
    side *= -m_unk_14C;
    BulletVertex *vertices = reinterpret_cast<BulletVertex *>(const_cast<Vertex *>(m_unk_138->m_vertex));
    const glitch::core::vector3df back = -m_unk_150;
    vertices[0].position = side + back;
    vertices[1].position = back - side;
    vertices[2].position = -side;
    vertices[3].position = side;

    side = -side.crossProduct(m_unk_150).normalize();
    side *= m_unk_14C;
    vertices[4].position = back + side;
    vertices[5].position = back - side;
    vertices[6].position = -side;
    vertices[7].position = side;

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver)
        return;

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), getAbsoluteTransformation());
    driver->setMaterial(m_unk_130, boost::intrusive_ptr<const glitch::video::CMaterialVertexAttributeMap>());
    driver->draw(m_vertexStreams, glitch::video::CPrimitiveStream(m_unk_13C, 0, 6, 0, 8, 1, 6), NULL);
}

void CBulletSceneNode::initNode(const boost::intrusive_ptr<glitch::video::ITexture> &texture, int a2, int a3)
{
    GetParameters(m_unk_130)->setParameterCvt(GetParameters(m_unk_130)->m_materialRenderer->getParameterID(glitch::video::ESPT_TEXTURE, 0), 0, texture);

    m_unk_14C = static_cast<float>(a2);
    m_unk_148 = static_cast<float>(a3);
}

void CBulletSceneNode::setDirection(const glitch::core::vector3df &direction)
{
    m_unk_150 = direction;
    m_boundingBox.reset(0.0f, 0.0f, 0.0f);
    m_boundingBox.addInternalPoint(direction);
    m_boundingBox.MinEdge.X -= m_unk_14C;
    m_boundingBox.MinEdge.Y -= m_unk_14C;
    m_boundingBox.MinEdge.Z -= m_unk_14C;
    m_unk_108 |= 0x100;
}

void CBulletSceneNode::onAnimate(unsigned int timeMs)
{
    glitch::scene::ISceneNode::onAnimate(timeMs);
}

bool CBulletSceneNode::onRegisterSceneNode()
{
    m_sceneManager->registerNodeForRendering(
        this,
        m_unk_130,
        reinterpret_cast<void *>(1),
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3),
        nullptr,
        0x7fffffff);

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

boost::intrusive_ptr<glitch::video::CMaterial> CBulletSceneNode::getMaterial(unsigned int) const
{
    return m_unk_130;
}

unsigned int CBulletSceneNode::getMaterialCount() const
{
    return 1;
}

void CBulletSceneNode::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}

struct SBulletVertex {
    SBulletVertex() : Pos(0.0f, 0.0f, 0.0f), TCoords(0.0f, 0.0f) {}

    glitch::core::vector3df Pos;
    glitch::core::vector2df TCoords;
    glitch::video::SColor Color;
};

enum { BULLET_VERTEX_COUNT = 8, BULLET_INDEX_COUNT = 12 };

CBulletSceneNode::CBulletSceneNode(glitch::scene::ISceneNode *parent)
    : glitch::scene::ISceneNode(-1, glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f}, glitch::core::vector3df(1.0f, 1.0f, 1.0f)),
      m_boundingBox(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f), m_sceneNode(parent), m_unk_144(true), m_unk_148(0.0f), m_unk_14C(0.0f), m_unk_150(0.0f, 0.0f, 0.0f)
{
    parent->addChild(this);
    m_unk_130 = m_sceneManager->m_unk_14->m_unk_B4->createMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(6));

    SBulletVertex *vertices = new SBulletVertex[BULLET_VERTEX_COUNT];
    vertices[0].TCoords = glitch::core::vector2df(1.0f, 0.0f);
    vertices[1].TCoords = glitch::core::vector2df(0.0f, 0.0f);
    vertices[2].TCoords = glitch::core::vector2df(0.0f, 1.0f);
    vertices[3].TCoords = glitch::core::vector2df(1.0f, 1.0f);
    vertices[4].TCoords = glitch::core::vector2df(1.0f, 0.0f);
    vertices[5].TCoords = glitch::core::vector2df(0.0f, 0.0f);
    vertices[6].TCoords = glitch::core::vector2df(0.0f, 1.0f);
    vertices[7].TCoords = glitch::core::vector2df(1.0f, 1.0f);
    vertices[3].Color.set(255, 255, 255, 255);
    vertices[0].Color = vertices[1].Color = vertices[2].Color = vertices[3].Color;
    vertices[7].Color.set(255, 255, 255, 255);
    vertices[4].Color = vertices[5].Color = vertices[6].Color = vertices[7].Color;

    m_vertexStreams = glitch::video::CVertexStreams::allocate(0x40002);
    m_unk_138 = m_sceneManager->m_unk_14->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(0), static_cast<glitch::video::E_BUFFER_USAGE>(4), 0, NULL, true);
    m_unk_138->reset(BULLET_VERTEX_COUNT * sizeof(SBulletVertex), vertices, true);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[0], glitch::video::SVertexStreamData(m_unk_138, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, sizeof(SBulletVertex)), false);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[1], glitch::video::SVertexStreamData(m_unk_138, 12, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 2, sizeof(SBulletVertex)), false);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[2], glitch::video::SVertexStreamData(m_unk_138, 20, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1), 4, sizeof(SBulletVertex)), false);
    m_vertexStreams->m_data = BULLET_VERTEX_COUNT;

    unsigned short *indices = new unsigned short[BULLET_INDEX_COUNT];
    indices[0] = 0;
    indices[1] = 1;
    indices[2] = 2;
    indices[3] = 0;
    indices[4] = 2;
    indices[5] = 3;
    indices[6] = 4;
    indices[7] = 5;
    indices[8] = 6;
    indices[9] = 4;
    indices[10] = 6;
    indices[11] = 7;
    m_unk_13C = m_sceneManager->m_unk_14->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(1), static_cast<glitch::video::E_BUFFER_USAGE>(4), 0, NULL, true);
    m_unk_13C->reset(BULLET_INDEX_COUNT * sizeof(unsigned short), indices, true);
    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);
}

CBulletSceneNode::~CBulletSceneNode()
{
    remove();
    m_unk_130 = NULL;
}
