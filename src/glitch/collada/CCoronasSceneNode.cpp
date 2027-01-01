// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSConstants.h"
#include <iostream>
#include "glitch/collada/CCoronasSceneNode.h"
#include "glitch/collada/SCoronas.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Printer.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include <stdio.h>
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace core {

stringc float2stringc(float value)
{
    const int LENGTH = 32;
    SScopedProcessArray<char> text(LENGTH + 1);
    snprintf(text.get(), LENGTH, "%f", value);
    return stringc(text.get());
}

}

namespace collada {
namespace {

const scene::E_SCENE_NODE_TYPE CORONAS_TYPE = static_cast<scene::E_SCENE_NODE_TYPE>(0x736e7263); // "crns"
const scene::E_SCENE_NODE_RENDER_PASS AUTOMATIC_PASS = static_cast<scene::E_SCENE_NODE_RENDER_PASS>(3);
const int DRAWN_LAST = 0x7fffffff;

const unsigned int STREAMS = 0x60000; // normals and colours
const int VERTEX_COUNT = 4;

const float DISTANCE_FOR_TURN = 50.0f;

const video::E_COMPARE_FUNC ALWAYS = static_cast<video::E_COMPARE_FUNC>(7);
const unsigned short NO_INDICES = 0xff;

}

CCoronasSceneNode::CCoronasSceneNode(const CColladaDatabase &database, video::IVideoDriver *driver, SCoronas &coronas, CRootSceneNode *root)
    : scene::ISceneNode(-1, core::vector3df(0.0f, 0.0f, 0.0f), core::quaternion(0.0f, 0.0f, 0.0f, 1.0f), core::vector3df(1.0f, 1.0f, 1.0f))
    , m_unk_11C(coronas.m_unk_10)
    , m_unk_120(coronas.m_unk_14)
    , m_unk_124(coronas.m_unk_18)
    , m_unk_128(coronas.m_unk_1C)
    , m_width(0.0f, 0.0f)
    , m_boundingBox(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f)
    , m_rootSceneNode(root)
{
    setName(coronas.m_unk_4);
    m_unk_12C = coronas.m_unk_20 != 0;
    m_width.Width = m_width.Height = 1.0f;
    m_width.Width = coronas.m_unk_8;
    m_width.Height = coronas.m_unk_C;

    m_unk_1E4 = video::CVertexStreams::allocate(static_cast<unsigned char>(1), STREAMS);
    boost::intrusive_ptr<video::IBuffer> buffer = driver->createBuffer(video::EBT_0, video::EBU_4, sizeof(m_vertices), m_vertices, false);
    m_unk_1E4->setupStreams(buffer, 0xffffffff);
    m_unk_1E4->m_data = VERTEX_COUNT;

    m_vertices[0].Color = video::SColor(255, 255, 255, 255);
    m_vertices[0].TCoords.set(1.0f, 1.0f);
    m_vertices[1].Color = video::SColor(255, 255, 255, 255);
    m_vertices[1].TCoords.set(1.0f, 0.0f);
    m_vertices[2].Color = video::SColor(255, 255, 255, 255);
    m_vertices[2].TCoords.set(0.0f, 1.0f);
    m_vertices[3].Color = video::SColor(255, 255, 255, 255);
    m_vertices[3].TCoords.set(0.0f, 0.0f);
    m_unk_118 = 0;
}

void CCoronasSceneNode::render(void *userData)
{
    video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;
    if (!camera || !driver) {
        return;
    }

    const core::matrix4 &projection = *driver->getTransform(video::ETS_PROJECTION);
    const core::matrix4 &view = *driver->getTransform(video::ETS_VIEW);
    core::matrix4 inverseProjection;
    projection.getInverse(inverseProjection);
    core::matrix4 inverseView;
    view.getInverse(inverseView);

    const core::vector3df worldPosition = getAbsolutePosition();
    core::vector3df position(worldPosition.X, worldPosition.Y, worldPosition.Z);
    core::vector3df cameraPosition;
    cameraPosition = camera->getAbsolutePosition();
    core::vector3df direction = cameraPosition - camera->getTarget();
    direction.normalize();
    m_vertices[0].Normal = direction;
    m_vertices[1].Normal = direction;
    m_vertices[2].Normal = direction;
    m_vertices[3].Normal = direction;

    // the axes of the screen in the world
    core::vector3df viewOrigin;
    inverseProjection.transformVect(viewOrigin, core::vector3df(0.0f, 0.0f, 0.0f));
    core::vector3df origin;
    inverseView.transformVect(origin, viewOrigin);

    core::vector3df right(1.0f, 0.0f, 0.0f);
    inverseProjection.transformVect(right);
    inverseView.transformVect(right);
    right = (right - origin).normalize() * m_width.Width * 2.0f;

    core::vector3df up(0.0f, 1.0f, 0.0f);
    inverseProjection.transformVect(up);
    inverseView.transformVect(up);
    up = (up - origin).normalize() * m_width.Height * 2.0f;

    // move the node onto the near plane
    core::vector3df viewPosition;
    view.transformVect(viewPosition, position);
    const float scale = 1.0f / (viewPosition.X * projection[2] + viewPosition.Y * projection[6] + viewPosition.Z * projection[10] + projection[14]);
    projection.transformVect(viewPosition);
    core::vector3df nearPoint(viewPosition.X * scale * 2.0f, viewPosition.Y * scale * 2.0f, 0.0f);
    inverseProjection.transformVect(nearPoint);
    inverseView.transformVect(nearPoint);
    core::vector3df center = nearPoint;
    center -= direction;

    core::matrix4 rotation;
    const float angle = (getAbsolutePosition() - cameraPosition).getLength() / DISTANCE_FOR_TURN * core::PI * m_unk_11C + m_unk_120;
    core::vector3df axis = direction;
    if (angle < 0.0f) {
        axis = -direction;
    }
    core::stringc text;
    text = core::float2stringc(angle);
    text += "\n";
    os::Printer::log(text.c_str(), ELOGL_1);
    core::quaternion turn;
    turn.fromAngleAxis(angle, axis);
    turn.getMatrix(rotation);
    rotation.transformVect(right);
    rotation.transformVect(up);

    m_vertices[0].Pos = center + right - up;
    m_vertices[1].Pos = center + right + up;
    m_vertices[2].Pos = center - right - up;
    m_vertices[3].Pos = center - right + up;

    if (userData) {
        const video::E_COMPARE_FUNC depthFunction = driver->getDepthFunc();
        driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);
        driver->setMaterial(m_unk_150, static_cast<const boost::intrusive_ptr<video::CVertexAttributeMap> *>(0));
        driver->setDepthFunc(ALWAYS);
        driver->draw(m_unk_1E4, video::CPrimitiveStream(0, VERTEX_COUNT, 0, VERTEX_COUNT, NO_INDICES, video::EPT_TRIANGLE_STRIP), 0);
        driver->setDepthFunc(depthFunction);
    }
}

CCoronasSceneNode::~CCoronasSceneNode()
{
}

bool CCoronasSceneNode::onRegisterSceneNode()
{
    if (!isBlocked()) {
        m_sceneManager->registerNodeForRendering(this, m_unk_150, reinterpret_cast<void *>(1), AUTOMATIC_PASS, 0, DRAWN_LAST);
    }
    return true;
}

bool CCoronasSceneNode::isBlocked()
{
    if (!m_unk_118) {
        return false;
    }
    const core::vector3df cameraPosition = m_sceneManager->m_cameraSceneNode->getAbsolutePosition();
    const core::vector3df position = getAbsolutePosition();
    const core::line3df line(position, cameraPosition);
    return m_unk_118(line);
}

void CCoronasSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    m_width.Width = in->getFloat("Width");
    m_width.Height = in->getFloat("Height");
    m_vertices[0].Color = in->getColor("VColor");
    setSize(m_width);
}

void CCoronasSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    out->addFloat("Width", m_width.Width);
    out->addFloat("Height", m_width.Height);
    out->addColor("VColor", m_vertices[0].Color);
}

void CCoronasSceneNode::setSize(const core::dimension2df &size)
{
    m_width = size;
    if (m_width.Width == 0.0f) {
        m_width.Width = 1.0f;
    }
    if (m_width.Height == 0.0f) {
        m_width.Height = 1.0f;
    }
}

const core::aabbox3df &CCoronasSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

scene::E_SCENE_NODE_TYPE CCoronasSceneNode::getType() const
{
    return CORONAS_TYPE;
}

}
}
