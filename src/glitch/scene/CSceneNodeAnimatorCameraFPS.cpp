// Copyright (C) 2002-2009 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Altered: the version of the Glitch engine, without collision response.
#include "glitch/scene/CSceneNodeAnimatorCameraFPS.h"
#include "glitch/SEvent.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/scene/ICameraSceneNode.h"

namespace glitch {
namespace scene {

namespace {

enum { EVENT_MOUSE = 1, EVENT_KEY = 2 };
enum { MOUSE_MOVED = 6 };
const E_SCENE_NODE_TYPE CAMERA = static_cast<E_SCENE_NODE_TYPE>(0x5f6d6163);

}

ISceneNodeAnimator *CSceneNodeAnimatorCameraFPS::createClone()
{
    return new CSceneNodeAnimatorCameraFPS(m_cursorControl, m_rotateSpeed, m_moveSpeed * 1000.0f, m_unk_1C, m_keyMap, m_unk_58, m_noVerticalMovement);
}

void CSceneNodeAnimatorCameraFPS::animateNode(ISceneNode *node, unsigned int timeMs)
{
    if (node->getType() != CAMERA) {
        return;
    }

    ICameraSceneNode *camera = static_cast<ICameraSceneNode *>(node);
    if (m_firstUpdate) {
        if (m_cursorControl) {
            m_unk_44 = m_unk_3C = m_cursorControl->getRelativePosition();
        }
        m_unk_20 = timeMs;
        m_firstUpdate = false;
    }

    const float timeDiff = static_cast<float>(timeMs - m_unk_20);
    m_unk_20 = timeMs;

    core::vector3df position = camera->getPosition();
    core::vector3df target = camera->getTarget() - camera->getAbsolutePosition();
    core::vector3df relativeRotation;
    relativeRotation = target.getHorizontalAngle();
    float relY = relativeRotation.Y;
    const float relX = relativeRotation.X;

    if (m_cursorControl) {
        if (m_unk_44 != m_unk_3C) {
            relY += (0.5f - m_unk_44.X) * m_rotateSpeed;
            const float x = relX - (0.5f - m_unk_44.Y) * m_rotateSpeed;
            if (x > m_unk_10 * 2 && x < 360.0f - m_unk_10) {
                relativeRotation.X = 360.0f - m_unk_10;
            } else if (x < 360.0f - m_unk_10 && x > m_unk_10) {
                relativeRotation.X = m_unk_10;
            } else {
                relativeRotation.X = x;
            }
            relativeRotation.Y = relY;
            m_cursorControl->setPosition(0.5f, 0.5f);
            m_unk_44 = m_unk_3C = m_cursorControl->getRelativePosition();
        }
    } else {
        relY += (0.5f - m_unk_44.X) * m_rotateSpeed;
        const float x = relX - (0.5f - m_unk_44.Y) * m_rotateSpeed;
        if (x > m_unk_10 * 2 && x < 360.0f - m_unk_10) {
            relativeRotation.X = 360.0f - m_unk_10;
        } else if (x > m_unk_10 && x < 360.0f - m_unk_10) {
            relativeRotation.X = m_unk_10;
        } else {
            relativeRotation.X = x;
        }
        relativeRotation.Y = relY;
        m_unk_3C = m_unk_44;
    }

    target.set(0.0f, 0.0f, 100.0f);
    core::vector3df direction = target;

    core::matrix4 rotation;
    rotation.setRotationDegrees(core::vector3df(relativeRotation.X, relativeRotation.Y, 0.0f));
    rotation.transformVect(target);

    if (m_noVerticalMovement) {
        rotation.setRotationDegrees(core::vector3df(0.0f, relativeRotation.Y, 0.0f));
        rotation.transformVect(direction);
    } else {
        direction = target;
    }
    direction.normalize();

    if (m_unk_4C[EKA_MOVE_FORWARD]) {
        position += direction * timeDiff * m_moveSpeed;
    }
    if (m_unk_4C[EKA_MOVE_BACKWARD]) {
        position -= direction * timeDiff * m_moveSpeed;
    }

    core::vector3df strafe = target;
    strafe = camera->getUpVector().crossProduct(strafe);
    if (m_noVerticalMovement) {
        strafe.Y = 0.0f;
    }
    strafe.normalize();

    if (m_unk_4C[EKA_STRAFE_LEFT]) {
        position += strafe * timeDiff * m_moveSpeed;
    }
    if (m_unk_4C[EKA_STRAFE_RIGHT]) {
        position -= strafe * timeDiff * m_moveSpeed;
    }
    if (m_unk_4C[EKA_JUMP_UP]) {
        position += camera->getUpVector() * timeDiff * m_unk_1C;
    }

    camera->setPosition(position);

    m_unk_24 = target;
    target += position;
    camera->setTarget(target);
}

CSceneNodeAnimatorCameraFPS::CSceneNodeAnimatorCameraFPS(gui::ICursorControl *cursorControl, float rotateSpeed, float moveSpeed, float jumpSpeed, SKeyMap *keyMap, unsigned int keyMapSize, bool noVerticalMovement)
    : m_cursorControl(cursorControl), m_unk_10(88.0f), m_moveSpeed(moveSpeed / 1000.0f), m_rotateSpeed(rotateSpeed), m_unk_1C(jumpSpeed), m_unk_20(0),
      m_firstUpdate(true), m_noVerticalMovement(noVerticalMovement), m_keyMap(keyMap), m_unk_58(keyMapSize)
{
    if (m_cursorControl) {
        m_cursorControl->grab();
    }
    allKeysUp();

    if (!m_keyMap || !m_unk_58) {
        m_unk_30.push_back(SCamKeyMap(EKA_MOVE_FORWARD, KEY_UP));
        m_unk_30.push_back(SCamKeyMap(EKA_MOVE_BACKWARD, KEY_DOWN));
        m_unk_30.push_back(SCamKeyMap(EKA_STRAFE_LEFT, KEY_LEFT));
        m_unk_30.push_back(SCamKeyMap(EKA_STRAFE_RIGHT, KEY_RIGHT));
        m_unk_30.push_back(SCamKeyMap(EKA_JUMP_UP, KEY_KEY_J));
    } else {
        setKeyMap(m_keyMap, m_unk_58);
    }
}

CSceneNodeAnimatorCameraFPS::~CSceneNodeAnimatorCameraFPS()
{
    if (m_cursorControl) {
        m_cursorControl->drop();
    }
}

bool CSceneNodeAnimatorCameraFPS::onEvent(const SEvent &event)
{
    switch (event.m_unk_0) {
    case EVENT_KEY:
        for (unsigned int i = 0; i < m_unk_30.size(); ++i) {
            if (m_unk_30[i].m_unk_4 == event.m_key) {
                m_unk_4C[m_unk_30[i].m_unk_0] = event.m_isKeyPressed;
                return true;
            }
        }
        break;

    case EVENT_MOUSE:
        if (event.m_mouseEvent == MOUSE_MOVED) {
            if (m_cursorControl) {
                m_unk_44 = m_cursorControl->getRelativePosition();
            } else {
                m_unk_44.X = (event.m_mouseX - 320) / 640.0f + 0.5f;
                m_unk_44.Y = (event.m_mouseY - 240) / 480.0f + 0.5f;
            }
            return true;
        }
        break;
    }
    return false;
}

void CSceneNodeAnimatorCameraFPS::setKeyMap(SKeyMap *map, unsigned int count)
{
    m_unk_30.clear();
    for (unsigned int i = 0; i < count; ++i) {
        switch (map[i].m_action) {
        case EKA_MOVE_FORWARD:
            m_unk_30.push_back(SCamKeyMap(EKA_MOVE_FORWARD, map[i].m_keyCode));
            break;
        case EKA_MOVE_BACKWARD:
            m_unk_30.push_back(SCamKeyMap(EKA_MOVE_BACKWARD, map[i].m_keyCode));
            break;
        case EKA_STRAFE_LEFT:
            m_unk_30.push_back(SCamKeyMap(EKA_STRAFE_LEFT, map[i].m_keyCode));
            break;
        case EKA_STRAFE_RIGHT:
            m_unk_30.push_back(SCamKeyMap(EKA_STRAFE_RIGHT, map[i].m_keyCode));
            break;
        case EKA_JUMP_UP:
            m_unk_30.push_back(SCamKeyMap(EKA_JUMP_UP, map[i].m_keyCode));
            break;
        default:
            break;
        }
    }
}

void CSceneNodeAnimatorCameraFPS::setVerticalMovement(bool allow)
{
    m_noVerticalMovement = !allow;
}

float CSceneNodeAnimatorCameraFPS::getMoveSpeed() const
{
    return m_moveSpeed;
}

float CSceneNodeAnimatorCameraFPS::getRotateSpeed() const
{
    return m_rotateSpeed;
}

void CSceneNodeAnimatorCameraFPS::setMoveSpeed(float speed)
{
    m_moveSpeed = speed;
}

void CSceneNodeAnimatorCameraFPS::setRotateSpeed(float speed)
{
    m_rotateSpeed = speed;
}

bool CSceneNodeAnimatorCameraFPS::isEventReceiverEnabled() const
{
    return true;
}

E_SCENE_NODE_ANIMATOR_TYPE CSceneNodeAnimatorCameraFPS::getType() const
{
    return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(7);
}

}
}
