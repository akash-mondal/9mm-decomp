#include "glitch/ps/PSConstants.h"
#include "glitch/gui/CGUIMeshViewer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIMeshViewer.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"



namespace glitch {
namespace gui {
HEADER_INLINE IGUIMeshViewer::~IGUIMeshViewer()
{
}
}
}

namespace glitch {
namespace gui {
HEADER_INLINE IGUIMeshViewer::IGUIMeshViewer(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_MESH_VIEWER, environment, parent, id, rectangle)
{
}
}
}

namespace glitch {
namespace gui {
CGUIMeshViewer::~CGUIMeshViewer()
{
}
}
}

namespace glitch {
namespace gui {
void CGUIMeshViewer::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();
	core::recti viewPort = m_unk_24;
	viewPort.LowerRightCorner.X -= 1;
	viewPort.LowerRightCorner.Y -= 1;
	viewPort.UpperLeftCorner.X += 1;
	viewPort.UpperLeftCorner.Y += 1;

	viewPort.clipAgainst(m_unk_34);

	// draw the frame

	core::recti frameRect(m_unk_24);
	frameRect.LowerRightCorner.Y = frameRect.UpperLeftCorner.Y + 1;
	skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DSHADOW), frameRect, &m_unk_34);

	frameRect.LowerRightCorner.Y = m_unk_24.LowerRightCorner.Y;
	frameRect.LowerRightCorner.X = frameRect.UpperLeftCorner.X + 1;
	skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DSHADOW), frameRect, &m_unk_34);

	frameRect = m_unk_24;
	frameRect.UpperLeftCorner.X = frameRect.LowerRightCorner.X - 1;
	skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DHIGHLIGHT), frameRect, &m_unk_34);

	frameRect = m_unk_24;
	frameRect.UpperLeftCorner.Y = m_unk_24.LowerRightCorner.Y - 1;
	frameRect.LowerRightCorner.Y = m_unk_24.LowerRightCorner.Y;
	skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DHIGHLIGHT), frameRect, &m_unk_34);

	// draw the mesh

	if (m_mesh)
	{
		//TODO: if outside of screen, dont draw.
		// - why is the absolute clipping rect not already the screen?

		core::recti oldViewPort = driver->m_unk_A0.back()->m_unk_1C;

		driver->setViewport(viewPort);

		core::matrix4 mat;

		//CameraControl->calculateProjectionMatrix(mat);
		//driver->setTransform(video::TS_PROJECTION, mat);

		mat.makeIdentity();
		mat.setTranslation(core::vector3df(0,0,0));
		driver->setTransform(video::ETS_WORLD, mat);

		//CameraControl->calculateViewMatrix(mat);
		//driver->setTransform(video::TS_VIEW, mat);

		driver->setMaterial(m_unk_BC, 0);

		unsigned int frame = 0;
		if(m_mesh->getFrameCount())
			frame = (os::Timer::getTime()/20)%m_mesh->getFrameCount();
		boost::intrusive_ptr<scene::IMesh> m = m_mesh->getMesh(frame);
		for (unsigned int i=0; i<m->getMeshBufferCount(); ++i)
		{
			boost::intrusive_ptr<scene::CMeshBuffer> mb = m->getMeshBuffer(i);
			driver->drawMeshBuffer(mb);
		}

		driver->setViewport(oldViewPort);
	}

	IGUIElement::draw();
}
}
}

namespace glitch {
namespace gui {
void CGUIMeshViewer::setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &mesh)
{

	m_mesh = mesh;

	/* This might be used for proper transformation etc.
	core::vector3df center(0.0f,0.0f,0.0f);
	core::aabbox3d<float> box;

	box = Mesh->getMesh(0)->getBoundingBox();
	center = (box.MaxEdge + box.MinEdge) / 2;
	*/
}
}
}

namespace glitch {
namespace gui {
CGUIMeshViewer::CGUIMeshViewer(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIMeshViewer(environment, parent, id, rectangle), m_mesh(0)
{
}
}
}

namespace glitch {
namespace gui {
void CGUIMeshViewer::setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
	m_unk_BC = material;
}
}
}

namespace glitch {
namespace gui {
boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CGUIMeshViewer::getMesh() const
{
	return m_mesh;
}
}
}

namespace glitch {
namespace gui {
boost::intrusive_ptr<glitch::video::CMaterial> CGUIMeshViewer::getMaterial() const
{
	return m_unk_BC;
}
}
}

namespace glitch {
namespace gui {
bool CGUIMeshViewer::onEvent(const glitch::SEvent &event)
{
	return IGUIElement::onEvent(event);
}
}
}
