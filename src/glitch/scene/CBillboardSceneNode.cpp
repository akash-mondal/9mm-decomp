#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/collada/CBillboardSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/IBillboardSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/core/aabbox3d.h"
#include "game/CGameObject.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/ITexture.h"

namespace glitch { namespace core {
extern glitch::core::matrix4 IdentityMatrix;
}}

namespace glitch {
namespace scene {
inline IBillboardSceneNode::IBillboardSceneNode(int id, const core::vector3df &position)
	: ISceneNode(id, position, core::quaternion(), core::vector3df(1.0f, 1.0f, 1.0f))
{
}
}
}

namespace glitch {
namespace scene {
CBillboardSceneNode::~CBillboardSceneNode()
{
}
}
}

namespace glitch {
namespace scene {
IBillboardSceneNode::~IBillboardSceneNode()
{
}
}
}

namespace glitch {
namespace scene {
E_SCENE_NODE_TYPE CBillboardSceneNode::getType() const
{
	return static_cast<E_SCENE_NODE_TYPE>(0x6c6c6962);
}
}
}

namespace glitch {
namespace scene {
ISceneNode *CBillboardSceneNode::clone()
{
	video::IVideoDriver *driver = m_sceneManager->m_unk_14;
	CBillboardSceneNode *node = new CBillboardSceneNode(driver, m_id, m_position, m_size, video::SColor(255, 255, 255, 255), video::SColor(255, 255, 255, 255));
	node->cloneMembers(this);
	node->m_material = m_material;
	return node;
}
}
}

namespace glitch {
namespace scene {
CBillboardSceneNode::CBillboardSceneNode(video::IVideoDriver *driver, int id, const core::vector3df &position, const core::dimension2df &size, video::SColor colorTop, video::SColor colorBottom)
	: IBillboardSceneNode(id, position)
{
	const unsigned int VERTEX_COUNT = 4;

	setSize(size);

	m_unk_1D0 = video::CVertexStreams::allocate(static_cast<unsigned char>(1), 0x60000);
	boost::intrusive_ptr<video::IBuffer> buffer = driver->createBuffer(video::EBT_0, video::EBU_4, sizeof(m_vertices), m_vertices, false);
	m_unk_1D0->setupStreams(buffer, 0xffffffff);
	m_unk_1D0->m_data = VERTEX_COUNT;

	m_vertices[0].TCoords.set(1.0f, 1.0f);
	m_vertices[0].Color = colorBottom;

	m_vertices[1].TCoords.set(1.0f, 0.0f);
	m_vertices[1].Color = colorTop;

	m_vertices[3].TCoords.set(0.0f, 0.0f);
	m_vertices[3].Color = colorTop;

	m_vertices[2].TCoords.set(0.0f, 1.0f);
	m_vertices[2].Color = colorBottom;
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::render(void *data)
{
	const unsigned short NO_INDICES = 0xff;

	video::IVideoDriver *driver = m_sceneManager->m_unk_14;
	ICameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;

	if (!camera || !driver)
		return;

	// make billboard look to camera
	core::vector3df pos = getAbsolutePosition();

	core::vector3df campos = camera->getAbsolutePosition();
	core::vector3df target = camera->getTarget();
	core::vector3df up = camera->getUpVector();
	core::vector3df view = target - campos;
	view.normalize();

	core::vector3df horizontal = view.crossProduct(up);
	if (horizontal.getLength() == 0)
		horizontal.set(up.Y, up.X, up.Z);
	horizontal.normalize();
	horizontal *= 0.5f * m_size.Width;

	core::vector3df vertical = view.crossProduct(horizontal);
	vertical.normalize();
	vertical *= 0.5f * m_size.Height;

	view *= -1.0f;

	for (int i = 0; i < 4; ++i)
		m_vertices[i].Normal = view;

	m_vertices[0].Pos = pos + horizontal + vertical;
	m_vertices[1].Pos = pos + horizontal - vertical;
	m_vertices[3].Pos = pos - horizontal - vertical;
	m_vertices[2].Pos = pos - horizontal + vertical;

	m_vertices[0].Pos = pos + m_rotation * (m_vertices[0].Pos - pos);
	m_vertices[1].Pos = pos + m_rotation * (m_vertices[1].Pos - pos);
	m_vertices[3].Pos = pos + m_rotation * (m_vertices[3].Pos - pos);
	m_vertices[2].Pos = pos + m_rotation * (m_vertices[2].Pos - pos);

	// draw
	if (data) {
		driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);
		driver->setMaterial(m_material, 0);
		driver->draw(m_unk_1D0, video::CPrimitiveStream(0, 4, 0, 4, NO_INDICES, video::EPT_TRIANGLE_STRIP), 0);
	}
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::setMaterial(const boost::intrusive_ptr<video::CMaterial> &material)
{
	m_material = material;
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IBillboardSceneNode::deserializeAttributes(in, options);

	m_size.Width = in->getFloat("Width");
	m_size.Height = in->getFloat("Height");
	m_vertices[1].Color = in->getColor( "Shade_Top" );
	m_vertices[0].Color = in->getColor( "Shade_Down" );

	setSize(m_size);
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IBillboardSceneNode::serializeAttributes(out, options);

	out->addFloat("Width", m_size.Width);
	out->addFloat("Height", m_size.Height);
	out->addColor ("Shade_Top", m_vertices[1].Color );
	out->addColor ("Shade_Down", m_vertices[0].Color );
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::getColor(glitch::video::SColor &topColor, glitch::video::SColor &bottomColor) const
{
	bottomColor = m_vertices[0].Color;
	topColor = m_vertices[1].Color;
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::setColor(const glitch::video::SColor &overallColor)
{
	for(unsigned int vertex = 0; vertex < 4; ++vertex)
		m_vertices[vertex].Color = overallColor;
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::setColor(const glitch::video::SColor &topColor, const glitch::video::SColor &bottomColor)
{
	m_vertices[0].Color = bottomColor;
	m_vertices[1].Color = topColor;
	m_vertices[2].Color = topColor;
	m_vertices[3].Color = bottomColor;
}
}
}

namespace glitch {
namespace scene {
const glitch::core::dimension2df &CBillboardSceneNode::getSize() const
{
	return m_size;
}
}
}

namespace glitch {
namespace scene {
unsigned int CBillboardSceneNode::getMaterialCount() const
{
	return 1;
}
}
}

namespace glitch {
namespace scene {
boost::intrusive_ptr<video::CMaterial> *CBillboardSceneNode::getMaterial(unsigned int value)
{
	return &m_material;
}
}
}

namespace glitch {
namespace scene {
void CBillboardSceneNode::setSize(const glitch::core::dimension2df &size)
{
	m_size = size;

	if (m_size.Width == 0.0f)
		m_size.Width = 1.0f;

	if (m_size.Height == 0.0f )
		m_size.Height = 1.0f;

	float avg = (size.Width + size.Height)/6;
	m_boundingBox.MinEdge.set(-avg,-avg,-avg);
	m_boundingBox.MaxEdge.set(avg,avg,avg);
}
}
}

namespace glitch {
namespace scene {
const glitch::core::aabbox3df &CBillboardSceneNode::getBoundingBox() const
{
	return m_boundingBox;
}
}
}

namespace glitch {
namespace scene {
bool CBillboardSceneNode::onRegisterSceneNode()
{
	m_sceneManager->registerNodeForRendering(this, m_material, reinterpret_cast<void *>(1), static_cast<E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);
	return true;
}
}
}
