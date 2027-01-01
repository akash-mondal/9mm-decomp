// glitch/scene/ISceneNode.cpp
// This file is based on ISceneNode.h of the Irrlicht Engine 1.5, altered to what this program contains.
// Copyright (C) 2002-2008 Nikolaus Gebhardt. For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/ISceneNode.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/detail/CMatrix4Base.h"
#include "glitch/core/quaternion.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/irrNames.h"
#include "glitch/video/CMaterial.h"
#include <cmath>
#include <cstring>
#include <cwchar>

namespace glitch { namespace core {

namespace detail {

template<typename T> CMatrix4Base<T> *CMatrix4Base<T>::mult34(const CMatrix4Base<T> &other, CMatrix4Base<T> &out) const
{
    if (definitelyIdentityMatrix) {
        memcpy(&out, &other, sizeof(T) * 16 + sizeof(bool));
        return &out;
    }
    if (other.definitelyIdentityMatrix) {
        memcpy(&out, this, sizeof(T) * 16 + sizeof(bool));
        return &out;
    }
    const T *const a = M;
    const T *const b = other.M;
    T *const c = out.M;
    c[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2];
    c[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2];
    c[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2];
    c[3] = 0;
    c[4] = a[0] * b[4] + a[4] * b[5] + a[8] * b[6];
    c[5] = a[1] * b[4] + a[5] * b[5] + a[9] * b[6];
    c[6] = a[2] * b[4] + a[6] * b[5] + a[10] * b[6];
    c[7] = 0;
    c[8] = a[0] * b[8] + a[4] * b[9] + a[8] * b[10];
    c[9] = a[1] * b[8] + a[5] * b[9] + a[9] * b[10];
    c[10] = a[2] * b[8] + a[6] * b[9] + a[10] * b[10];
    c[11] = 0;
    c[12] = a[0] * b[12] + a[4] * b[13] + a[8] * b[14] + a[12];
    c[13] = a[1] * b[12] + a[5] * b[13] + a[9] * b[14] + a[13];
    c[14] = a[2] * b[12] + a[6] * b[13] + a[10] * b[14] + a[14];
    c[15] = 1;
    out.definitelyIdentityMatrix = false;
    return &out;
}

template CMatrix4Base<float> *CMatrix4Base<float>::mult34(const CMatrix4Base<float> &, CMatrix4Base<float> &) const;

}

template<typename T> vector3d<T> CMatrix4<T>::getScale() const
{
    vector3d<T> scale;
    scale.X = vector3d<T>(M[0], M[1], M[2]).getLength();
    scale.Y = vector3d<T>(M[4], M[5], M[6]).getLength();
    scale.Z = vector3d<T>(M[8], M[9], M[10]).getLength();
    return scale;
}

template vector3d<float> CMatrix4<float>::getScale() const;

}

namespace scene {

namespace {

enum E_SCENE_NODE_FLAG {
    ESNF_VISIBLE = 0x1,
    ESNF_SCALE_CHANGED = 0x2,
    ESNF_ROTATION_CHANGED = 0x4,
    ESNF_POSITION_CHANGED = 0x8,
    ESNF_TRANSFORMATION_CHANGED = ESNF_SCALE_CHANGED | ESNF_ROTATION_CHANGED | ESNF_POSITION_CHANGED,
    ESNF_RELATIVE_UPDATED = 0x10,
    ESNF_ABSOLUTE_UPDATED = 0x20,
    ESNF_PARENT_CHANGED = 0x40,
    ESNF_DEBUG_OBJECT = 0x80,
    ESNF_BOX_CHANGED = 0x100,
    ESNF_ANIMATED = 0x200,
    ESNF_ANIMATED_ONLY_IF_VISIBLE = 0x400
};

typedef std::list<ISceneNodeAnimator *, core::SAllocator<ISceneNodeAnimator *> > AnimatorList;

}

struct ISceneNode::SSceneNodeDisposer {
    void operator()(ISceneNode *node) const
    {
        node->m_parent = 0;
        node->drop();
    }
};

ISceneNode::~ISceneNode()
{
    removeAll();
    if (m_triangleSelector)
        m_triangleSelector->drop();
}

void ISceneNode::setAbsoluteTransformation(core::matrix4 &matrix)
{
    m_absoluteTransformation = matrix;
    if (m_parent) {
        core::matrix4 inverse(core::matrix4::EM4CONST_NOTHING);
        m_parent->getAbsoluteTransformation().getInverse(inverse);
        m_unk_54 = inverse * matrix;
    } else {
        m_unk_54 = m_absoluteTransformation;
    }

    m_position = m_unk_54.getTranslation();

    core::matrix4 rotation(core::matrix4::EM4CONST_IDENTITY);
    const core::vector3df xAxis(m_unk_54.M[0], m_unk_54.M[1], m_unk_54.M[2]);
    m_scale.X = xAxis.getLength();
    float inverseLength = 1.0f / m_scale.X;
    rotation.M[0] = xAxis.X * inverseLength;
    rotation.M[1] = xAxis.Y * inverseLength;
    rotation.M[2] = xAxis.Z * inverseLength;
    const core::vector3df &yRow = *reinterpret_cast<const core::vector3df *>(&m_unk_54.M[4]);
    const core::vector3df yAxis(yRow.X, yRow.Y, yRow.Z);
    m_scale.Y = yAxis.getLength();
    inverseLength = 1.0f / m_scale.Y;
    rotation.M[4] = yAxis.X * inverseLength;
    rotation.M[5] = yAxis.Y * inverseLength;
    rotation.M[6] = yAxis.Z * inverseLength;
    const core::vector3df &zRow = *reinterpret_cast<const core::vector3df *>(&m_unk_54.M[8]);
    const core::vector3df zAxis(zRow.X, zRow.Y, zRow.Z);
    m_scale.Z = zAxis.getLength();
    inverseLength = 1.0f / m_scale.Z;
    rotation.definitelyIdentityMatrix = false;
    rotation.M[8] = zAxis.X * inverseLength;
    rotation.M[9] = zAxis.Y * inverseLength;
    rotation.M[10] = zAxis.Z * inverseLength;

    m_rotation = rotation;
    m_unk_108 |= ESNF_ABSOLUTE_UPDATED;
}

void ISceneNode::setRelativeTransformation(const core::matrix4 &matrix)
{
    setPosition(matrix.getTranslation());
    setRotation(matrix);
    setScale(matrix.getScale());
    m_unk_54 = matrix;
    m_unk_108 &= ~ESNF_TRANSFORMATION_CHANGED;
    m_unk_108 |= ESNF_RELATIVE_UPDATED;
}

void ISceneNode::setName(const char *name)
{
    m_name = name;
}

void ISceneNode::removeAnimators()
{
    for (AnimatorList::iterator it = m_animators.begin(); it != m_animators.end(); ++it) {
        (*it)->onUnbind(this);
        (*it)->drop();
    }
    m_animators.clear();
}

void ISceneNode::addBindedAnimator(ISceneNodeAnimator *animator)
{
    if (animator) {
        for (AnimatorList::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); it++) {
            if (*it == animator)
                return;
        }
        animator->grab();
        m_unk_F0.push_back(animator);
    }
}

void ISceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    if (!in)
        return;

    m_name = in->getString("Name");
    m_id = in->getInt("Id");

    setPosition(in->getVector3d("Position"));
    if (wcscmp(L"vector3d", in->getAttributeTypeString("Rotation")) == 0) {
        core::vector3df rotation = in->getVector3d("Rotation");
        rotation *= 3.141593f / 180.0f;
        setRotation(rotation);
    } else {
        setRotation(in->getQuaternion("Rotation"));
    }
    setScale(in->getVector3d("Scale"));

    setVisible(in->getBool("Visible"));
    m_automaticCulling = static_cast<E_CULLING_TYPE>(in->getEnum("AutomaticCulling", AutomaticCullingNames));
    if (in->getBool("IsDebugObject"))
        m_unk_108 |= ESNF_DEBUG_OBJECT;
    else
        m_unk_108 &= ~ESNF_DEBUG_OBJECT;

    if (options && options->m_unk_0 == 2) {
        setCameraOffset(in->getFloat("Camera Offset"));
        setRenderingLayer(in->getInt("Rendering Layer"));
    }
    updateAbsolutePosition(false);
}

static inline void addVisibleFlag(io::IAttributes *out, unsigned char v)
{
    out->addBool("Visible", v);
}

void ISceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    if (!out)
        return;

    out->addString("Name", m_name.c_str());
    out->addInt("Id", m_id);

    out->addVector3d("Position", getPosition());
    out->addQuaternion("Rotation", getRotation());
    out->addVector3d("Scale", getScale());

    addVisibleFlag(out, static_cast<unsigned char>(m_unk_108) & ESNF_VISIBLE);
    out->addEnum("AutomaticCulling", static_cast<int>(m_automaticCulling), AutomaticCullingNames);
    out->addBool("IsDebugObject", (m_unk_108 & ESNF_DEBUG_OBJECT) != 0);

    if (options && options->m_unk_0 == 2) {
        out->addFloat("Camera Offset", getCameraOffset());
        out->addInt("Rendering Layer", getRenderingLayer());
    }
}

void ISceneNode::removeBindedAnimators()
{
    for (AnimatorList::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); ++it) {
        (*it)->onUnbind(this);
        (*it)->drop();
    }
    m_unk_F0.clear();
}

void ISceneNode::removeBindedAnimator(ISceneNodeAnimator *animator)
{
    for (AnimatorList::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); ++it) {
        if (*it == animator) {
            animator->onUnbind(this);
            (*it)->drop();
            m_unk_F0.erase(it);
            return;
        }
    }
}

bool ISceneNode::removeChild(ISceneNode *child)
{
    if (child->m_parent != this)
        return false;

    child->m_parent->m_children.erase_and_dispose(ChildList::s_iterator_to(*child), SSceneNodeDisposer());
    return true;
}

ISceneNode::ISceneNode(int id, const core::vector3df &position, const core::quaternion &rotation, const core::vector3df &scale)
    : m_absoluteTransformation(core::matrix4::EM4CONST_IDENTITY)
    , m_unk_54(core::matrix4::EM4CONST_IDENTITY)
    , m_position(position)
    , m_rotation(rotation)
    , m_scale(scale)
    , m_parent(0)
    , m_id(id)
    , m_sceneManager(0)
    , m_triangleSelector(0)
    , m_automaticCulling(ECT_FALSE)
    , m_unk_108(ESNF_VISIBLE | ESNF_TRANSFORMATION_CHANGED | ESNF_ANIMATED | ESNF_ANIMATED_ONLY_IF_VISIBLE)
    , m_gameData(0)
    , m_cameraOffset(0.0f)
    , m_renderingLayer(0)
{
    updateAbsolutePosition(false);
}

void ISceneNode::cloneMembers(ISceneNode *source)
{
    m_name = source->m_name;
    m_absoluteTransformation = source->m_absoluteTransformation;
    m_unk_54 = source->m_unk_54;
    m_position = source->m_position;
    m_rotation = source->m_rotation;
    m_scale = source->m_scale;
    m_id = source->m_id;
    setTriangleSelector(source->m_triangleSelector);
    m_automaticCulling = source->m_automaticCulling;
    m_unk_108 = source->m_unk_108;
    m_sceneManager = 0;

    for (ChildList::iterator it = source->m_children.begin(); it != source->m_children.end(); ++it) {
        ISceneNode *child = it->clone();
        addChild(child);
        child->drop();
    }
    for (AnimatorList::iterator it = source->m_animators.begin(); it != source->m_animators.end(); ++it) {
        ISceneNodeAnimator *animator = (*it)->createClone();
        if (animator) {
            addAnimator(animator);
            animator->drop();
        }
    }
}

const core::matrix4 &ISceneNode::getRelativeTransformation() const
{
    if (m_unk_108 & ESNF_TRANSFORMATION_CHANGED) {
        if (m_unk_108 & (ESNF_SCALE_CHANGED | ESNF_ROTATION_CHANGED)) {
            m_unk_54 = m_rotation.getMatrix();
            if (m_scale.X != 1.0f || m_scale.Y != 1.0f || m_scale.Z != 1.0f)
                m_unk_54.postScale(m_scale);
            m_unk_54.setTranslation(m_position);
        } else {
            m_unk_54.setTranslation(m_position);
        }
        m_unk_108 &= ~ESNF_TRANSFORMATION_CHANGED;
        m_unk_108 |= ESNF_RELATIVE_UPDATED;
    }
    return m_unk_54;
}

void ISceneNode::onAnimate(unsigned int time)
{
    if ((!(m_unk_108 & ESNF_ANIMATED_ONLY_IF_VISIBLE) || (m_unk_108 & ESNF_VISIBLE)) && (m_unk_108 & ESNF_ANIMATED)) {
        for (AnimatorList::iterator it = m_animators.begin(); it != m_animators.end(); ++it)
            (*it)->animateNode(this, time);
        updateAbsolutePosition(false);
        for (ChildList::iterator it = m_children.begin(); it != m_children.end(); it++)
            it->onAnimate(time);
        m_unk_108 &= ~ESNF_ABSOLUTE_UPDATED;
    }
}


void ISceneNode::onUpdateTime(unsigned int time)
{
    if ((m_unk_108 & ESNF_VISIBLE) && (m_unk_108 & ESNF_ANIMATED)) {
        for (AnimatorList::iterator it = m_animators.begin(); it != m_animators.end(); ++it)
            (*it)->updateTime(time);
        for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
            it->onUpdateTime(time);
    }
}

core::vector3df ISceneNode::getAbsolutePosition() const
{
    return m_absoluteTransformation.getTranslation();
}

void ISceneNode::setNodeHierarchyAsShadowCaster(bool isCaster)
{
    for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
        it->setNodeHierarchyAsShadowCaster(isCaster);
}

void ISceneNode::addAnimator(ISceneNodeAnimator *animator)
{
    if (animator) {
        m_animators.push_back(animator);
        animator->grab();
        animator->onBind(this);
    }
}

void ISceneNode::setTriangleSelector(ITriangleSelector *selector)
{
    if (m_triangleSelector)
        m_triangleSelector->drop();
    m_triangleSelector = selector;
    if (m_triangleSelector)
        m_triangleSelector->grab();
}

void ISceneNode::setScale(const core::vector3df &scale)
{
    m_scale = scale;
    m_unk_108 |= ESNF_SCALE_CHANGED;
}

void ISceneNode::setPosition(const core::vector3df &position)
{
    m_position = position;
    m_unk_108 |= ESNF_POSITION_CHANGED;
}

void ISceneNode::removeAnimator(ISceneNodeAnimator *animator)
{
    for (AnimatorList::iterator it = m_animators.begin(); it != m_animators.end(); ++it) {
        if (*it == animator) {
            animator->onUnbind(this);
            (*it)->drop();
            m_animators.erase(it);
            return;
        }
    }
}

void ISceneNode::addChild(ISceneNode *child)
{
    if (child && child != this) {
        child->grab();
        child->remove();
        m_children.push_back(*child);
        child->setParent(this);
        if (m_sceneManager)
            m_sceneManager->notifyHierarchyChanged();
    }
}

void ISceneNode::removeAll()
{
    m_children.clear_and_dispose(SSceneNodeDisposer());
    if (m_sceneManager)
        m_sceneManager->notifyHierarchyChanged();
}

ISceneNode *ISceneNode::getSceneNodeFromUID(const char *uid)
{
    if (strcasecmp(getUID(), uid) == 0)
        return this;
    for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it) {
        ISceneNode *node = it->getSceneNodeFromUID(uid);
        if (node)
            return node;
    }
    return 0;
}

ISceneNode *ISceneNode::getSceneNodeFromName(const char *name)
{
    if (strcasecmp(getName(), name) == 0)
        return this;
    for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it) {
        ISceneNode *node = it->getSceneNodeFromName(name);
        if (node)
            return node;
    }
    return 0;
}

ISceneNode *ISceneNode::getSceneNodeFromScopeID(const char *scopeID)
{
    if (strcasecmp(getScopeID(), scopeID) == 0)
        return this;
    for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it) {
        ISceneNode *node = it->getSceneNodeFromScopeID(scopeID);
        if (node)
            return node;
    }
    return 0;
}

void ISceneNode::setName(const core::stringc &name)
{
    m_name = name;
}

void ISceneNode::updateAbsolutePosition(bool updateChildren)
{
    if (m_parent) {
        if ((m_parent->m_unk_108 & ESNF_ABSOLUTE_UPDATED) || (m_unk_108 & (ESNF_TRANSFORMATION_CHANGED | ESNF_RELATIVE_UPDATED | ESNF_PARENT_CHANGED))) {
            m_parent->getAbsoluteTransformation().base().mult34(getRelativeTransformation().base(), m_absoluteTransformation.base());
            m_unk_108 |= ESNF_ABSOLUTE_UPDATED | ESNF_BOX_CHANGED;
            m_unk_108 &= ~(ESNF_RELATIVE_UPDATED | ESNF_PARENT_CHANGED);
        }
    } else if (m_unk_108 & (ESNF_TRANSFORMATION_CHANGED | ESNF_RELATIVE_UPDATED | ESNF_PARENT_CHANGED)) {
        m_absoluteTransformation = getRelativeTransformation();
        m_unk_108 |= ESNF_ABSOLUTE_UPDATED | ESNF_BOX_CHANGED;
        m_unk_108 &= ~(ESNF_RELATIVE_UPDATED | ESNF_PARENT_CHANGED);
    }

    if (updateChildren) {
        for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
            it->updateAbsolutePosition(true);
    }
}

const core::aabbox3df &ISceneNode::getTransformedBoundingBox() const
{
    if (m_unk_108 & ESNF_BOX_CHANGED) {
        m_unk_C0 = getBoundingBox();
        m_absoluteTransformation.transformBoxEx(m_unk_C0);
        m_unk_108 &= ~ESNF_BOX_CHANGED;
    }
    return m_unk_C0;
}

boost::intrusive_ptr<video::CMaterial> ISceneNode::getMaterial(unsigned int) const
{
    return 0;
}

const char *ISceneNode::getName() const
{
    return m_name.c_str();
}

void ISceneNode::resetTransform(bool)
{
}

void ISceneNode::onMaterialChanged()
{
}

int ISceneNode::getRenderingLayer() const
{
    return m_renderingLayer;
}

void ISceneNode::setRenderingLayer(int layer)
{
    m_renderingLayer = layer;
}

float ISceneNode::getCameraOffset() const
{
    return m_cameraOffset;
}

void ISceneNode::setCameraOffset(float offset)
{
    m_cameraOffset = offset;
}

void *ISceneNode::getGameData() const
{
    return m_gameData;
}

void ISceneNode::setGameData(void *data)
{
    m_gameData = data;
}

ISceneNode *ISceneNode::clone()
{
    return 0;
}

E_SCENE_NODE_TYPE ISceneNode::getType() const
{
    return static_cast<E_SCENE_NODE_TYPE>(0x6e6b6e75); // "unkn"
}

ISceneNode *ISceneNode::getParent() const
{
    return m_parent;
}

ITriangleSelector *ISceneNode::getTriangleSelector() const
{
    return m_triangleSelector;
}

void ISceneNode::setParent(ISceneNode *parent)
{
    grab();
    remove();
    m_parent = parent;
    m_unk_108 |= ESNF_PARENT_CHANGED;
    if (m_parent && m_sceneManager != m_parent->m_sceneManager)
        setSceneManager(m_parent->m_sceneManager);
    drop();
}

const char *ISceneNode::getUserPropertyStr() const
{
    return 0;
}

int ISceneNode::getUserProperty() const
{
    return 0;
}

const ISceneNode::ChildList &ISceneNode::getChildren() const
{
    return m_children;
}

bool ISceneNode::isDebugObject() const
{
    return (m_unk_108 & ESNF_DEBUG_OBJECT) != 0;
}

void ISceneNode::setIsDebugObject(bool isDebugObject)
{
    if (isDebugObject)
        m_unk_108 |= ESNF_DEBUG_OBJECT;
    else
        m_unk_108 &= ~ESNF_DEBUG_OBJECT;
}

void ISceneNode::setAutomaticCulling(E_CULLING_TYPE type)
{
    m_automaticCulling = type;
}

const core::vector3df &ISceneNode::getPosition() const
{
    return m_position;
}

void ISceneNode::setRotation(const core::quaternion &rotation)
{
    m_rotation = rotation;
    m_unk_108 |= ESNF_ROTATION_CHANGED;
}

const core::quaternion &ISceneNode::getRotation() const
{
    return m_rotation;
}

const core::vector3df &ISceneNode::getScale() const
{
    return m_scale;
}

void ISceneNode::notifyMaterialChanged()
{
}

unsigned int ISceneNode::getMaterialCount() const
{
    return 0;
}

const AnimatorList &ISceneNode::getAnimators() const
{
    return m_animators;
}

void ISceneNode::remove()
{
    if (m_parent)
        m_parent->removeChild(this);
}

const char *ISceneNode::getScopeID() const
{
    return "";
}

char *ISceneNode::getUID() const
{
    return "";
}

void ISceneNode::setID(int id)
{
    m_id = id;
}

int ISceneNode::getID() const
{
    return m_id;
}

void ISceneNode::setVisible(bool isVisible)
{
    if (isVisible)
        m_unk_108 |= ESNF_VISIBLE;
    else
        m_unk_108 &= ~ESNF_VISIBLE;
}

void ISceneNode::onChangedSceneManager()
{
}

void ISceneNode::notifyVisibilityChanged(bool)
{
}

int ISceneNode::getRenderVertexCount(void *) const
{
    return -1;
}

bool ISceneNode::onRegisterSceneNode()
{
    return true;
}

void ISceneNode::onDelete()
{
    removeBindedAnimators();
    removeAnimators();
}

}}
