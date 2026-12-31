#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"
#include "functions.h"
#include "globals.h"
#include "glitch/SEvent.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/SViewFrustum.h"

namespace glitch {
namespace scene {
enum EMouseInput
{
	LMOUSE_PRESSED_DOWN,
	RMOUSE_PRESSED_DOWN,
	MMOUSE_PRESSED_DOWN,
	LMOUSE_LEFT_UP,
	RMOUSE_LEFT_UP,
	MMOUSE_LEFT_UP,
	MOUSE_MOVED,
	MOUSE_WHEEL,
	MOUSE_COUNT
};
}
}
namespace glitch {
namespace scene {
const int EVENT_MOUSE = 1;
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimatorCameraMaya::~ISceneNodeAnimatorCameraMaya()
{
}
}
}

namespace glitch {
namespace scene {
E_SCENE_NODE_ANIMATOR_TYPE CSceneNodeAnimatorCameraMaya::getType() const
{
	return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(8);
}
}
}

namespace glitch {
namespace scene {
bool CSceneNodeAnimatorCameraMaya::isEventReceiverEnabled() const
{
	return true;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorCameraMaya::~CSceneNodeAnimatorCameraMaya()
{
	if (m_cursorControl)
		m_cursorControl->drop();
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorCameraMaya::animateNode(ISceneNode *node, unsigned int timeMs)
{
	// Left button: rotate around the camera pivot
	// Left and right button, or middle button: move along the view direction
	// Right button: move on the camera plane

	if (node->getType() != ESNT_CAMERA)
		return;

	ICameraSceneNode *camera = static_cast<ICameraSceneNode *>(node);

	if (m_sceneNode != camera)
	{
		m_unk_60 = camera->getTarget();
		m_sceneNode = camera;
	}

	m_unk_54 = camera->getTarget();

	const SViewFrustum &frustum = camera->getViewFrustum();

	float rotationX = m_unk_4C;
	float rotationY = m_unk_50;
	float zoom = m_unk_48;

	if ((isMouseKeyDown(0) && isMouseKeyDown(2)) || isMouseKeyDown(1))
	{
		if (!m_unk_20)
		{
			m_unk_38 = m_unk_70;
			m_unk_20 = true;
			zoom = m_unk_48;
		}
		else
		{
			const float targetMinDistance = 0.1f;
			const float old = zoom;
			zoom += (m_unk_38.X - m_unk_70.X) * m_zoomSpeed;

			if (zoom < targetMinDistance)
				zoom = targetMinDistance;
			else if (zoom < 0.0f)
				zoom = old;
		}
	}
	else
	{
		if (m_unk_20)
		{
			const float old = m_unk_48;
			m_unk_48 = m_unk_48 + (m_unk_38.X - m_unk_70.X) * m_zoomSpeed;
			zoom = m_unk_48;

			if (zoom < 0.0f)
				zoom = m_unk_48 = old;
		}
		m_unk_20 = false;
	}

	// Translation

	core::vector3df translate(m_unk_60);
	core::vector3df upVector(camera->getUpVector());

	core::vector3df tvectX = m_unk_14 - m_unk_54;
	tvectX = upVector.crossProduct(tvectX);
	tvectX.normalize();

	core::vector3df tvectY = frustum.getFarLeftDown() - frustum.getFarRightDown();
	tvectY = (upVector.Y > 0 ? m_unk_14 - m_unk_54 : m_unk_54 - m_unk_14).crossProduct(tvectY);
	tvectY.normalize();

	if (isMouseKeyDown(2) && !m_unk_20)
	{
		if (!m_unk_23)
		{
			m_unk_40 = m_unk_70;
			m_unk_23 = true;
		}
		else
		{
			translate += tvectX * (m_unk_40.X - m_unk_70.X) * m_moveSpeed
				+ tvectY * (m_unk_40.Y - m_unk_70.Y) * m_moveSpeed;
		}
	}
	else
	{
		if (m_unk_23)
		{
			translate += tvectX * (m_unk_40.X - m_unk_70.X) * m_moveSpeed
				+ tvectY * (m_unk_40.Y - m_unk_70.Y) * m_moveSpeed;
			m_unk_60 = translate;
		}
		m_unk_23 = false;
	}

	// Rotation

	if (isMouseKeyDown(0) && !m_unk_20)
	{
		if (!m_unk_21)
		{
			m_unk_30 = m_unk_70;
			m_unk_21 = true;
			rotationX = m_unk_4C;
			rotationY = m_unk_50;
		}
		else
		{
			rotationX += (m_unk_30.X - m_unk_70.X) * m_rotateSpeed;
			rotationY += (m_unk_30.Y - m_unk_70.Y) * m_rotateSpeed;
		}
	}
	else
	{
		if (m_unk_21)
		{
			m_unk_4C = m_unk_4C + (m_unk_30.X - m_unk_70.X) * m_rotateSpeed;
			m_unk_50 = m_unk_50 + (m_unk_30.Y - m_unk_70.Y) * m_rotateSpeed;
			rotationX = m_unk_4C;
			rotationY = m_unk_50;
		}
		m_unk_21 = false;
	}

	m_unk_54 = translate;

	m_unk_14.X = zoom + m_unk_54.X;
	m_unk_14.Y = m_unk_54.Y;
	m_unk_14.Z = m_unk_54.Z;

	m_unk_14.rotateXYBy(rotationY, m_unk_54);
	m_unk_14.rotateXZBy(rotationX, m_unk_54);

	// The up vector is turned along, else the picture jitters at the poles

	upVector.set(0, 1, 0);
	upVector.rotateXYBy(-rotationY);
	upVector.rotateXZBy(rotationX + 180.0f);

	camera->setPosition(m_unk_14);
	camera->setTarget(m_unk_54);
	camera->setUpVector(upVector);
}
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimator *CSceneNodeAnimatorCameraMaya::createClone()
{
	CSceneNodeAnimatorCameraMaya *newAnimator =
		new CSceneNodeAnimatorCameraMaya(m_cursorControl, m_rotateSpeed, m_zoomSpeed, m_moveSpeed);
	return newAnimator;
}
}
}

namespace glitch {
namespace scene {
float CSceneNodeAnimatorCameraMaya::getZoomSpeed() const
{
	return m_zoomSpeed;
}
}
}

namespace glitch {
namespace scene {
float CSceneNodeAnimatorCameraMaya::getMoveSpeed() const
{
	return m_moveSpeed;
}
}
}

namespace glitch {
namespace scene {
float CSceneNodeAnimatorCameraMaya::getRotateSpeed() const
{
	return m_rotateSpeed;
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorCameraMaya::setZoomSpeed(float speed)
{
	m_zoomSpeed = speed;
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorCameraMaya::setMoveSpeed(float speed)
{
	m_moveSpeed = speed;
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorCameraMaya::setRotateSpeed(float speed)
{
	m_rotateSpeed = speed;
}
}
}

// place unknown
namespace glitch {
namespace scene {
CSceneNodeAnimatorCameraMaya::CSceneNodeAnimatorCameraMaya(gui::ICursorControl *cursor, float rotate, float zoom, float translate)
	: m_cursorControl(cursor), m_unk_20(false), m_unk_21(false), m_unk_22(false),
	m_unk_23(false), m_zoomSpeed(zoom), m_rotateSpeed(rotate), m_moveSpeed(translate),
	m_unk_48(70.0f), m_unk_4C(0.0f), m_unk_50(0.0f), m_sceneNode(0), m_unk_70(0.5f, 0.5f)
{
	if (m_cursorControl)
	{
		m_cursorControl->grab();
		m_unk_70 = m_cursorControl->getRelativePosition();
	}

	allKeysUp();
}
}
}

namespace glitch {
namespace scene {
bool CSceneNodeAnimatorCameraMaya::onEvent(const SEvent &event)
{
	if (event.m_unk_0 != EVENT_MOUSE)
		return false;

	switch (event.m_mouseEvent)
	{
	case LMOUSE_PRESSED_DOWN:
		m_unk_C[0] = true;
		break;
	case RMOUSE_PRESSED_DOWN:
		m_unk_C[2] = true;
		break;
	case MMOUSE_PRESSED_DOWN:
		m_unk_C[1] = true;
		break;
	case LMOUSE_LEFT_UP:
		m_unk_C[0] = false;
		break;
	case RMOUSE_LEFT_UP:
		m_unk_C[2] = false;
		break;
	case MMOUSE_LEFT_UP:
		m_unk_C[1] = false;
		break;
	case MOUSE_MOVED:
		m_unk_70 = m_cursorControl->getRelativePosition();
		break;
	case MOUSE_WHEEL:
	case MOUSE_COUNT:
		return false;
	}
	return true;
}
}
}

namespace glitch {
namespace scene {
bool CSceneNodeAnimatorCameraMaya::isMouseKeyDown(int key)
{
	return m_unk_C[key];
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorCameraMaya::allKeysUp()
{
	for (int i = 0; i < 3; ++i)
		m_unk_C[i] = false;
}
}
}
