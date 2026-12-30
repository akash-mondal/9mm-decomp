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
#include "functions.h"
#include "globals.h"

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>
> CMaterialParameters;

const glitch::core::aabbox3df &CBulletSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

glitch::scene::E_SCENE_NODE_TYPE CBulletSceneNode::getType() const
{
    return glitch::scene::ESNT_BULLET;
}

void CBulletSceneNode::render(void *)
{
    glitch::core::vector3df camPos = m_sceneManager->m_cameraSceneNode->getAbsolutePosition();
    glitch::core::vector3df nodePos = getAbsolutePosition();

    glitch::core::vector3df toCam;
    toCam.X = nodePos.X - camPos.X;
    toCam.Y = nodePos.Y - camPos.Y;
    toCam.Z = nodePos.Z - camPos.Z;
    toCam.normalize();

    glitch::core::vector3df side1;
    side1.X = toCam.Y * m_unk_150.Z - m_unk_150.Y * toCam.Z;
    side1.Y = toCam.Z * m_unk_150.X - m_unk_150.Z * toCam.X;
    side1.Z = toCam.X * m_unk_150.Y - m_unk_150.X * toCam.Y;
    side1.normalize();

    float halfWidth1 = -m_unk_14C;
    float s1x = side1.X * halfWidth1;
    float s1y = side1.Y * halfWidth1;
    float s1z = side1.Z * halfWidth1;

    float *verts = reinterpret_cast<float *>(const_cast<Vertex *>(m_unk_138->m_vertex));
    float backX = -m_unk_150.X;
    float backY = -m_unk_150.Y;
    float backZ = -m_unk_150.Z;

    verts[0] = s1x + backX;
    verts[1] = s1y + backY;
    verts[2] = s1z + backZ;

    verts[6] = backX - s1x;
    verts[7] = backY - s1y;
    verts[8] = backZ - s1z;

    verts[12] = -s1x;
    verts[13] = -s1y;
    verts[14] = -s1z;

    verts[18] = s1x;
    verts[19] = s1y;
    verts[20] = s1z;

    glitch::core::vector3df side2;
    side2.X = s1y * m_unk_150.Z - m_unk_150.Y * s1z;
    side2.Y = s1z * m_unk_150.X - m_unk_150.Z * s1x;
    side2.Z = s1x * m_unk_150.Y - m_unk_150.X * s1y;
    side2.normalize();

    float halfWidth2 = m_unk_14C;
    float s2x = -side2.X * halfWidth2;
    float s2y = -side2.Y * halfWidth2;
    float s2z = -side2.Z * halfWidth2;

    verts[24] = backX + s2x;
    verts[25] = backY + s2y;
    verts[26] = backZ + s2z;

    verts[30] = backX - s2x;
    verts[31] = backY - s2y;
    verts[32] = backZ - s2z;

    verts[36] = -s2x;
    verts[37] = -s2y;
    verts[38] = -s2z;

    verts[42] = s2x;
    verts[43] = s2y;
    verts[44] = s2z;

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (driver) {
        driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), getAbsoluteTransformation());
        driver->setMaterial(m_unk_130, boost::intrusive_ptr<const glitch::video::CMaterialVertexAttributeMap>(NULL));

        glitch::video::CPrimitiveStream prim;
        prim.m_buffer = m_unk_13C.get();
        if (prim.m_buffer) {
            prim.m_buffer->grab();
        }
        prim.m_unk_4 = 0;
        prim.m_unk_8 = 6;
        prim.m_unk_C = 0;
        prim.m_unk_10 = 8;
        prim.m_unk_14 = 1;
        prim.m_unk_16 = 6;

        boost::intrusive_ptr<const glitch::video::CVertexStreams> streams(m_vertexStreams);
        driver->draw(streams, prim, NULL);

        if (prim.m_buffer) {
            prim.m_buffer->drop();
        }
    }
}

void CBulletSceneNode::initNode(const boost::intrusive_ptr<glitch::video::ITexture> &texture, int a2, int a3)
{
    CMaterialParameters *parameters = reinterpret_cast<CMaterialParameters *>(m_unk_130.get());
    unsigned short parameterId = parameters->m_materialRenderer->getParameterID(
        glitch::video::ESPT_TEXTURE, 0);
    parameters->setParameterCvt(parameterId, 0, texture);

    m_unk_14C = static_cast<float>(a2);
    m_unk_148 = static_cast<float>(a3);
}

void CBulletSceneNode::setDirection(const glitch::core::vector3df &direction)
{
    m_unk_150 = direction;
    m_boundingBox.MaxEdge = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_boundingBox.MinEdge = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

    if (0.0f < direction.X)
        m_boundingBox.MaxEdge.X = direction.X;
    if (m_boundingBox.MaxEdge.Y < direction.Y)
        m_boundingBox.MaxEdge.Y = direction.Y;
    if (m_boundingBox.MaxEdge.Z < direction.Z)
        m_boundingBox.MaxEdge.Z = direction.Z;

    if (direction.X < m_boundingBox.MinEdge.X)
        m_boundingBox.MinEdge.X = direction.X;
    if (direction.Y < m_boundingBox.MinEdge.Y)
        m_boundingBox.MinEdge.Y = direction.Y;
    if (direction.Z < m_boundingBox.MinEdge.Z)
        m_boundingBox.MinEdge.Z = direction.Z;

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
