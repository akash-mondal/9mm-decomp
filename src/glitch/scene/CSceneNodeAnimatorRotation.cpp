// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSceneNodeAnimatorRotation.h"
#include "glitch/core/math.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {

CSceneNodeAnimatorRotation::CSceneNodeAnimatorRotation(unsigned int time, const core::quaternion &rotation)
    : m_rotation(rotation), m_unk_1C(time)
{
}

void CSceneNodeAnimatorRotation::animateNode(ISceneNode *node, unsigned int timeMs)
{
    if (node) {
        const unsigned int elapsed = timeMs - m_unk_1C;
        if (elapsed != 0) {
            core::quaternion rotation;
            rotation = node->getRotation();
            const float factor = elapsed / 10.0f;
            node->setRotation(rotation + m_rotation * factor);
            m_unk_1C = timeMs;
        }
    }
}

void CSceneNodeAnimatorRotation::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *) const
{
    out->addQuaternion("Rotation", m_rotation);
}

void CSceneNodeAnimatorRotation::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *)
{
    m_rotation = in->getQuaternion("Rotation");
}

ISceneNodeAnimator *CSceneNodeAnimatorRotation::createClone()
{
    CSceneNodeAnimatorRotation *animator = new CSceneNodeAnimatorRotation(m_unk_1C, m_rotation);
    return animator;
}

E_SCENE_NODE_ANIMATOR_TYPE CSceneNodeAnimatorRotation::getType() const
{
    return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(3);
}

CSceneNodeAnimatorRotation::~CSceneNodeAnimatorRotation()
{
}

}}
