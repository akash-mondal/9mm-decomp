// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace core {

template<typename T0> CMatrix4<T0> buildProjectionMatrixOrtho(T0 widthOfViewVolume, T0 heightOfViewVolume, T0 zNear, T0 zFar)
{
	CMatrix4<T0> M(CMatrix4<T0>::EM4CONST_NOTHING);
	M[0] = 2.0f / widthOfViewVolume;
	M[1] = 0;
	M[2] = 0;
	M[3] = 0;

	M[4] = 0;
	M[5] = 2.0f / heightOfViewVolume;
	M[6] = 0;
	M[7] = 0;

	M[8] = 0;
	M[9] = 0;
	M[10] = 1.0f / (zFar - zNear);
	M[11] = 0;

	M[12] = 0;
	M[13] = 0;
	M[14] = zNear / (zNear - zFar);
	M[15] = 1;
	return M;
}

template<typename T0> CMatrix4<T0> buildProjectionMatrixPerspectiveFov(T0 fieldOfViewRadians, T0 aspectRatio, T0 zNear, T0 zFar)
{
	const double h = 1.0 / tan(fieldOfViewRadians / 2.0);
	const T0 w = (T0)(h / aspectRatio);

	CMatrix4<T0> M(CMatrix4<T0>::EM4CONST_NOTHING);
	M[0] = w;
	M[1] = 0;
	M[2] = 0;
	M[3] = 0;

	M[4] = 0;
	M[5] = (T0)h;
	M[6] = 0;
	M[7] = 0;

	M[8] = 0;
	M[9] = 0;
	M[10] = zFar / (zFar - zNear);
	M[11] = 1;

	M[12] = 0;
	M[13] = 0;
	M[14] = -zNear * zFar / (zFar - zNear);
	M[15] = 0;
	return M;
}

template<typename T0> CMatrix4<T0> buildProjectionMatrixPerspectiveFovInfinity(T0 fieldOfViewRadians, T0 aspectRatio, T0 zNear)
{
	const double h = 1.0 / tan(fieldOfViewRadians / 2.0);
	const T0 w = (T0)(h / aspectRatio);

	CMatrix4<T0> M(CMatrix4<T0>::EM4CONST_NOTHING);
	M[0] = w;
	M[1] = 0;
	M[2] = 0;
	M[3] = 0;

	M[4] = 0;
	M[5] = (T0)h;
	M[6] = 0;
	M[7] = 0;

	M[8] = 0;
	M[9] = 0;
	M[10] = 1;
	M[11] = 1;

	M[12] = 0;
	M[13] = 0;
	M[14] = -zNear;
	M[15] = 0;
	return M;
}

template<typename T0> CMatrix4<T0> buildCameraLookAtMatrix(const vector3d<T0>& position, const vector3d<T0>& target, const vector3d<T0>& upVector)
{
	vector3d<T0> zaxis = target - position;
	zaxis.normalize();

	vector3d<T0> xaxis = zaxis.crossProduct(upVector);
	xaxis.normalize();

	const vector3d<T0> yaxis = xaxis.crossProduct(zaxis);

	CMatrix4<T0> M(CMatrix4<T0>::EM4CONST_NOTHING);
	M[0] = xaxis.X;
	M[1] = yaxis.X;
	M[2] = zaxis.X;
	M[3] = 0;

	M[4] = xaxis.Y;
	M[5] = yaxis.Y;
	M[6] = zaxis.Y;
	M[7] = 0;

	M[8] = xaxis.Z;
	M[9] = yaxis.Z;
	M[10] = zaxis.Z;
	M[11] = 0;

	M[12] = -xaxis.dotProduct(position);
	M[13] = -yaxis.dotProduct(position);
	M[14] = -zaxis.dotProduct(position);
	M[15] = 1;
	return M;
}

namespace detail {

template<typename T0> void CMatrix4Base<T0>::setbyproduct(const CMatrix4Base<T0>& a, const CMatrix4Base<T0>& b)
{
	CMatrix4<T0>& result = *reinterpret_cast<CMatrix4<T0>*>(this);
	if (a.definitelyIdentityMatrix)
		result = reinterpret_cast<const CMatrix4<T0>&>(b);
	else if (b.definitelyIdentityMatrix)
		result = reinterpret_cast<const CMatrix4<T0>&>(a);
	else
		setbyproduct_nocheck(a, b);
}

}}}

namespace glitch { namespace scene {

const video::E_TRANSFORMATION_STATE VIEW = static_cast<video::E_TRANSFORMATION_STATE>(0);
const video::E_TRANSFORMATION_STATE WORLD = static_cast<video::E_TRANSFORMATION_STATE>(1);
const video::E_TRANSFORMATION_STATE PROJECTION = static_cast<video::E_TRANSFORMATION_STATE>(2);

void SViewFrustum::setTransformState(video::E_TRANSFORMATION_STATE state)
{
	switch (state)
	{
	case VIEW:
		m_matrices[MATRIX_VIEW_PROJECTION].setbyproduct_nocheck(m_matrices[MATRIX_PROJECTION], m_matrices[MATRIX_VIEW]);
		m_matrices[MATRIX_VIEW_INVERSE] = m_matrices[MATRIX_VIEW];
		m_matrices[MATRIX_VIEW_INVERSE].makeInverse();
		break;
	case WORLD:
		m_matrices[MATRIX_WORLD_VIEW_PROJECTION].setbyproduct(m_matrices[MATRIX_VIEW_PROJECTION], m_matrices[MATRIX_WORLD]);
		break;
	default:
		break;
	}
}

void SViewFrustum::recalculateBoundingBox()
{
	m_unk_6C.reset(m_unk_0);

	m_unk_6C.addInternalPoint(getFarLeftUp());
	m_unk_6C.addInternalPoint(getFarRightUp());
	m_unk_6C.addInternalPoint(getFarLeftDown());
	m_unk_6C.addInternalPoint(getFarRightDown());
}

void SViewFrustum::setFrom(const core::matrix4& mat)
{
	// left clipping plane
	m_planes[PLANE_LEFT].Normal.X = mat[3] + mat[0];
	m_planes[PLANE_LEFT].Normal.Y = mat[7] + mat[4];
	m_planes[PLANE_LEFT].Normal.Z = mat[11] + mat[8];
	m_planes[PLANE_LEFT].D = mat[15] + mat[12];

	// right clipping plane
	m_planes[PLANE_RIGHT].Normal.X = mat[3] - mat[0];
	m_planes[PLANE_RIGHT].Normal.Y = mat[7] - mat[4];
	m_planes[PLANE_RIGHT].Normal.Z = mat[11] - mat[8];
	m_planes[PLANE_RIGHT].D = mat[15] - mat[12];

	// top clipping plane
	m_planes[PLANE_TOP].Normal.X = mat[3] - mat[1];
	m_planes[PLANE_TOP].Normal.Y = mat[7] - mat[5];
	m_planes[PLANE_TOP].Normal.Z = mat[11] - mat[9];
	m_planes[PLANE_TOP].D = mat[15] - mat[13];

	// bottom clipping plane
	m_planes[PLANE_BOTTOM].Normal.X = mat[3] + mat[1];
	m_planes[PLANE_BOTTOM].Normal.Y = mat[7] + mat[5];
	m_planes[PLANE_BOTTOM].Normal.Z = mat[11] + mat[9];
	m_planes[PLANE_BOTTOM].D = mat[15] + mat[13];

	// far clipping plane
	m_planes[PLANE_FAR].Normal.X = mat[3] - mat[2];
	m_planes[PLANE_FAR].Normal.Y = mat[7] - mat[6];
	m_planes[PLANE_FAR].Normal.Z = mat[11] - mat[10];
	m_planes[PLANE_FAR].D = mat[15] - mat[14];

	// near clipping plane
	m_planes[PLANE_NEAR].Normal.X = mat[2];
	m_planes[PLANE_NEAR].Normal.Y = mat[6];
	m_planes[PLANE_NEAR].Normal.Z = mat[10];
	m_planes[PLANE_NEAR].D = mat[14];

	// normalize normals
	for (int i = 0; i != PLANE_COUNT; ++i)
	{
		core::plane3df& plane = m_planes[i];
		const float len = -core::reciprocal_squareroot(plane.Normal.getLengthSQ());
		plane.Normal *= len;
		plane.D *= len;
	}

	// make bounding box
	recalculateBoundingBox();
}

ICameraSceneNode::ICameraSceneNode(int id, const core::vector3df& position, const core::vector3df& rotation, const core::vector3df& scale)
	: ISceneNode(id, position, core::quaternion(rotation), scale), m_isOrthogonal(false)
{
}

scene::E_SCENE_NODE_TYPE CCameraSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x5f6d6163);
}

void CCameraSceneNode::setInputReceiverEnabled(bool enabled)
{
	m_isInputReceiverEnabled = enabled;
}

bool CCameraSceneNode::isInputReceiverEnabled() const
{
		return m_isInputReceiverEnabled;
}

const core::matrix4 &CCameraSceneNode::getProjectionMatrix() const
{
    return m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION];
}

const core::matrix4 &CCameraSceneNode::getViewMatrix() const
{
    return m_viewFrustum.m_matrices[SViewFrustum::MATRIX_VIEW];
}

const core::vector3df &CCameraSceneNode::getTarget() const
{
	return m_target;
}

const core::vector3df &CCameraSceneNode::getUpVector() const
{
	return m_upVector;
}

float CCameraSceneNode::getNearValue() const
{
	return m_nearValue;
}

float CCameraSceneNode::getFarValue() const
{
	return m_farValue;
}

float CCameraSceneNode::getAspectRatio() const
{
	return m_aspectRatio;
}

float CCameraSceneNode::getFOV() const
{
	return m_fov;
}

bool CCameraSceneNode::getFarToInifinity()
{
    return m_farToInifinity;
}

void CCameraSceneNode::setNearValue(float f)
{
	m_nearValue = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setFarValue(float f)
{
	m_farValue = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setAspectRatio(float f)
{
	m_aspectRatio = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setFOV(float f)
{
	m_fov = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setMAG(float value)
{
    m_unk_138 = value;
    recalculateProjectionMatrix();
}

void CCameraSceneNode::setFarToInifinity(bool value)
{
    m_farToInifinity = value;
    recalculateProjectionMatrix();
}

const core::aabbox3df &CCameraSceneNode::getBoundingBox() const
{
	return m_viewFrustum.m_unk_6C;
}

const scene::SViewFrustum &CCameraSceneNode::getViewFrustum() const
{
    return m_viewFrustum;
}

void CCameraSceneNode::setTarget(const core::vector3df &value)
{
    m_target.X = value.X;
    m_target.Y = value.Y;
    m_target.Z = value.Z;
}

void CCameraSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
	ISceneNode::serializeAttributes(out, options);

	out->addVector3d("Target", m_target);
	out->addVector3d("UpVector", m_upVector);
	out->addFloat("Fovy", m_fov);
	out->addFloat("Aspect", m_aspectRatio);
	out->addFloat("ZNear", m_nearValue);
	out->addFloat("ZFar", m_farValue);
}

void CCameraSceneNode::setProjectionMatrix(const core::matrix4 &matrix42, bool enabled)
{
    m_isOrthogonal = enabled;
    m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION] = matrix42;
    m_viewFrustum.setTransformState(static_cast<video::E_TRANSFORMATION_STATE>(2));
}

void CCameraSceneNode::recalculateProjectionMatrix()
{
	if (isOrthogonal())
	{
		const float height = m_unk_138 * 2.0f;
		m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION] = core::buildProjectionMatrixOrtho(height * m_aspectRatio, height, m_nearValue, m_farValue);
	}
	else if (m_farToInifinity)
		m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION] = core::buildProjectionMatrixPerspectiveFovInfinity(m_fov, m_aspectRatio, m_nearValue);
	else
		m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION] = core::buildProjectionMatrixPerspectiveFov(m_fov, m_aspectRatio, m_nearValue, m_farValue);
	m_viewFrustum.setTransformState(PROJECTION);
}

CCameraSceneNode::CCameraSceneNode(int id, const core::vector3df& position, const core::vector3df& lookat, bool farToInfinity)
	: ICameraSceneNode(id, position, core::vector3df(0.0f, 0.0f, 0.0f), core::vector3df(1.0f, 1.0f, 1.0f)),
	m_target(lookat), m_upVector(0.0f, 1.0f, 0.0f), m_nearValue(1.0f), m_farValue(3000.0f),
	m_farToInifinity(farToInfinity), m_isInputReceiverEnabled(true)
{
	// set default projection
	m_fov = core::PI / 2.5f;
	m_aspectRatio = 4.0f / 3.0f;
	recalculateProjectionMatrix();
	setAutomaticCulling(ECT_FALSE);
}

void CCameraSceneNode::setUpVector(const core::vector3df &pos)
{
	m_upVector = pos;
}

void CCameraSceneNode::render(void *data)
{
    video::IVideoDriver *videoDriver = m_sceneManager->m_unk_14;
    if (videoDriver) {
        videoDriver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(2), m_viewFrustum.m_matrices[SViewFrustum::MATRIX_PROJECTION]);
        videoDriver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(0), m_viewFrustum.m_matrices[SViewFrustum::MATRIX_VIEW]);
    }
}

void CCameraSceneNode::remove()
{
    scene::CSceneManager *sceneManager = m_sceneManager;
    if (sceneManager != 0 && sceneManager->m_cameraSceneNode == this) {
        sceneManager->setActiveCamera(0);
    }
    scene::ISceneNode::remove();
}

bool CCameraSceneNode::onEvent(const glitch::SEvent &event)
{
	if (!m_isInputReceiverEnabled)
		return false;

	// send events to event receiving animators

	std::list<ISceneNodeAnimator*, core::SAllocator<ISceneNodeAnimator*> >::iterator ait = m_animators.begin();
	
	for (; ait != m_animators.end(); ++ait)
		if ((*ait)->isEventReceiverEnabled() && (*ait)->onEvent(event))
			return true;

	// if nobody processed the event, return false
	return false;
}

void CCameraSceneNode::recalculateViewArea()
{
	m_viewFrustum.m_unk_0 = getAbsolutePosition();
	m_viewFrustum.setFrom(m_viewFrustum.m_matrices[SViewFrustum::MATRIX_VIEW_PROJECTION]);
}

void CCameraSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
	ISceneNode::deserializeAttributes(in, options);

	m_target = in->getVector3d("Target");
	m_upVector = in->getVector3d("UpVector");
	m_fov = in->getFloat("Fovy");
	if (m_sceneManager && m_sceneManager->m_unk_14)
	{
		const core::dimension2di& screenSize = m_sceneManager->m_unk_14->m_unk_A0.back()->m_unk_C;
		m_aspectRatio = (float)screenSize.Width / (float)screenSize.Height;
	}
	else
		m_aspectRatio = 4.0f / 3.0f;
	m_nearValue = in->getFloat("ZNear");
	m_farValue = in->getFloat("ZFar");

	recalculateProjectionMatrix();
	recalculateViewArea();
}

void CCameraSceneNode::recalculateMatrices()
{
	core::vector3df pos = getAbsolutePosition();
	core::vector3df tgtv = m_target - pos;

	// if upvector and vector to the target are the same, we have a
	// problem. so solve this problem:
	core::vector3df up = m_upVector;
	const float dp = __builtin_fabsf(tgtv.normalize().dotProduct(up.normalize()));
	if (core::equals(dp, 1.0f))
		up.X += 0.5f;

	m_viewFrustum.m_matrices[SViewFrustum::MATRIX_VIEW] = core::buildCameraLookAtMatrix(pos, m_target, up);
	m_viewFrustum.setTransformState(VIEW);
	recalculateViewArea();
}

static inline bool isSameCamera(const glitch::scene::ICameraSceneNode *a, const glitch::scene::ICameraSceneNode *b)
{
	return a == b;
}

bool CCameraSceneNode::onRegisterSceneNode()
{
	recalculateMatrices();
	const ICameraSceneNode *const activeCamera = m_sceneManager->m_cameraSceneNode;
	if (isSameCamera(this, activeCamera))
		m_sceneManager->registerNodeForRendering(this, 0, 0, ESNRP_0, 0, 0x7fffffff);
	return true;
}

void CCameraSceneNode::onChangedSceneManager()
{
	if (m_sceneManager && m_sceneManager->m_unk_14)
	{
		const core::dimension2di& screenSize = m_sceneManager->m_unk_14->m_unk_A0.back()->m_unk_C;
		m_aspectRatio = (float)screenSize.Width / (float)screenSize.Height;
	}
	else
		m_aspectRatio = 4.0f / 3.0f;
	recalculateProjectionMatrix();
	recalculateViewArea();
}

}}
