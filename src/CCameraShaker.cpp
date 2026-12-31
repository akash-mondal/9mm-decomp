#include "glitch/ps/PSConstants.h"
#include "game/CCameraShaker.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/IDevice.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"

extern glitch::IDevice *g_device;
float getRand(float, float);

CCameraShaker *CCameraShaker::m_instance;

void CCameraShaker::UpdateCamera(int delta)
{
    if (m_unk_8) {
        UpdateRecoil(delta);
        m_unk_C -= delta;
        if (m_unk_C < 0)
            Reset();
    } else if (m_unk_0) {
        UpdateShake(delta);
        m_unk_4 -= delta;
        if (m_unk_4 < 0) {
            glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
            StartShaking(0, zero, zero, zero, zero);
        }
    }
}

void CCameraShaker::UpdateRecoil(int delta)
{
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df rotation;
    rotation = transform.getRotationDegrees();
    if (rotation.X >= 180.0f)
        rotation.X -= 360.0f;

    rotation += glitch::core::vector3df(delta * -0.004f, 0.0f, 0.0f);
    transform.setRotationRadians(rotation * glitch::core::DEGTORAD);
    camera->setRelativeTransformation(transform);
}

void CCameraShaker::StartRecoil()
{
    Reset();
    m_unk_8 = true;
    m_unk_C = 500;

    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::vector3df currentRotation =
        camera->getRelativeTransformation().getRotationDegrees();
    m_unk_10 = currentRotation.X;
    m_unk_14 = currentRotation.Y;
    m_unk_18 = currentRotation.Z;

    camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df rotation;
    rotation = transform.getRotationDegrees();
    if (rotation.X >= 180.0f)
        rotation.X -= 360.0f;

    rotation += glitch::core::vector3df(2.1f, 0.0f, 0.0f);
    transform.setRotationRadians(rotation * glitch::core::DEGTORAD);
    camera->setRelativeTransformation(transform);
}

void CCameraShaker::StartShaking(int duration, glitch::core::vector3df rotationAmplitude,
                                glitch::core::vector3df rotationPeriod,
                                glitch::core::vector3df translationAmplitude,
                                glitch::core::vector3df translationPeriod)
{
    if (duration > 0) {
        if (m_unk_0)
            Reset();
        m_unk_0 = true;

        glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
        glitch::core::vector3df rotation = camera->getRelativeTransformation().getRotationDegrees();
        m_unk_40 = rotation.X;
        m_unk_44 = rotation.Y;
        m_unk_48 = rotation.Z;
        while (m_unk_40 >= 180.0f)
            m_unk_40 -= 360.0f;
        while (m_unk_40 < -180.0f)
            m_unk_40 += 360.0f;
        while (m_unk_44 >= 180.0f)
            m_unk_44 -= 360.0f;
        while (m_unk_44 < -180.0f)
            m_unk_44 += 360.0f;
        while (m_unk_48 >= 180.0f)
            m_unk_48 -= 360.0f;
        while (m_unk_48 < -180.0f)
            m_unk_48 += 360.0f;

        const glitch::core::matrix4 &transform = camera->getRelativeTransformation();
        glitch::core::vector3df position(transform.M[12], transform.M[13], transform.M[14]);
        m_unk_74 = position.X;
        m_unk_78 = position.Y;
        m_unk_7C = position.Z;
        m_unk_28 = rotationAmplitude.X;
        m_unk_2C = rotationAmplitude.Y;
        m_unk_30 = rotationAmplitude.Z;
        m_unk_1C = rotationPeriod.X;
        m_unk_20 = rotationPeriod.Y;
        m_unk_24 = rotationPeriod.Z;
        m_unk_5C = translationAmplitude.X;
        m_unk_60 = translationAmplitude.Y;
        m_unk_64 = translationAmplitude.Z;
        m_unk_50 = translationPeriod.X;
        m_unk_54 = translationPeriod.Y;
        m_unk_58 = translationPeriod.Z;
        float rotationZ = getRand(0.001f, m_unk_24);
        float rotationY = getRand(0.001f, m_unk_20);
        m_unk_34 = getRand(0.001f, m_unk_1C);
        m_unk_38 = rotationY;
        m_unk_3C = rotationZ;
        float translationZ = getRand(0.001f, m_unk_58);
        float translationY = getRand(0.001f, m_unk_54);
        m_unk_68 = getRand(0.001f, m_unk_50);
        m_unk_6C = translationY;
        m_unk_70 = translationZ;
        m_unk_4C = false;
        m_unk_4D = false;
        m_unk_4E = false;
        m_unk_80 = false;
        m_unk_81 = false;
        m_unk_82 = false;
    } else {
        Reset();
        m_unk_0 = false;
    }
    m_unk_4 = duration;
}

void CCameraShaker::Reset()
{
    m_unk_0 = false;
    m_unk_4 = 0;
    m_unk_1C = 0.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = 0.0f;
    m_unk_28 = 0.0f;
    m_unk_2C = 0.0f;
    m_unk_30 = 0.0f;
    m_unk_34 = 0.0f;
    m_unk_38 = 0.0f;
    m_unk_3C = 0.0f;
    m_unk_4C = false;
    m_unk_4D = false;
    m_unk_4E = false;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_6C = 0.0f;
    m_unk_70 = 0.0f;
    m_unk_80 = false;
    m_unk_81 = false;
    m_unk_82 = false;
    m_unk_8 = false;
    m_unk_C = 0;

    ResetCameraRotation();
    ResetCameraTranslation();
}

void CCameraShaker::ResetCameraRotation()
{
    const float degreesToRadians = 0.017453292f;
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df rotation(m_unk_40 * degreesToRadians,
                                     m_unk_44 * degreesToRadians,
                                     m_unk_48 * degreesToRadians);
    transform.setRotationRadians(rotation);
    camera->setRelativeTransformation(transform);
}

CCameraShaker *CCameraShaker::GetInstance()
{
    if (m_instance == 0)
        m_instance = new CCameraShaker();
    return m_instance;
}

void CCameraShaker::UpdateShake(int delta)
{
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df rotation = transform.getRotationDegrees();
    glitch::core::vector3df position = transform.getTranslation();
    while (rotation.X >= 180.0f)
        rotation.X -= 360.0f;
    while (rotation.X < -180.0f)
        rotation.X += 360.0f;
    while (rotation.Y >= 180.0f)
        rotation.Y -= 360.0f;
    while (rotation.Y < -180.0f)
        rotation.Y += 360.0f;
    while (rotation.Z >= 180.0f)
        rotation.Z -= 360.0f;
    while (rotation.Z < -180.0f)
        rotation.Z += 360.0f;

    const glitch::core::vector3df startRotation(m_unk_40, m_unk_44, m_unk_48);
    glitch::core::vector3df rotationOffset;
    rotationOffset.X = rotation.X - startRotation.X;
    while (rotationOffset.X >= 180.0f)
        rotationOffset.X -= 360.0f;
    while (rotationOffset.X < -180.0f)
        rotationOffset.X += 360.0f;
    rotationOffset.Y = rotation.Y - startRotation.Y;
    while (rotationOffset.Y >= 180.0f)
        rotationOffset.Y -= 360.0f;
    while (rotationOffset.Y < -180.0f)
        rotationOffset.Y += 360.0f;
    rotationOffset.Z = rotation.Z - startRotation.Z;
    while (rotationOffset.Z >= 180.0f)
        rotationOffset.Z -= 360.0f;
    while (rotationOffset.Z < -180.0f)
        rotationOffset.Z += 360.0f;
    glitch::core::vector3df offset = position - glitch::core::vector3df(m_unk_74, m_unk_78, m_unk_7C);

    glitch::core::vector3df rotationChange(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df positionChange(0.0f, 0.0f, 0.0f);
    const float elapsed = delta;
    glitch::core::vector3df rotationStep(elapsed * m_unk_28, elapsed * m_unk_2C, elapsed * m_unk_30);
    glitch::core::vector3df positionStep(elapsed * m_unk_5C, elapsed * m_unk_60, elapsed * m_unk_64);

    if (m_unk_4C) {
        if (rotationOffset.X < m_unk_34) {
            m_unk_34 = getRand(-m_unk_1C, m_unk_1C);
            m_unk_4C = rotationOffset.X > m_unk_34;
        } else {
            rotationChange.X -= rotationStep.X;
        }
    } else {
        if (rotationOffset.X > m_unk_34) {
            m_unk_34 = getRand(-m_unk_1C, m_unk_1C);
            m_unk_4C = rotationOffset.X > m_unk_34;
        } else {
            rotationChange.X += rotationStep.X;
        }
    }

    if (m_unk_80) {
        if (offset.X < m_unk_68) {
            m_unk_68 = getRand(-m_unk_50, m_unk_50);
            m_unk_80 = offset.X > m_unk_68;
        } else {
            positionChange.X -= positionStep.X;
        }
    } else {
        if (offset.X > m_unk_68) {
            m_unk_68 = getRand(-m_unk_50, m_unk_50);
            m_unk_80 = offset.X > m_unk_68;
        } else {
            positionChange.X += positionStep.X;
        }
    }

    if (m_unk_4D) {
        if (rotationOffset.Y < m_unk_38) {
            m_unk_38 = getRand(-m_unk_20, m_unk_20);
            m_unk_4D = rotationOffset.Y > m_unk_38;
        } else {
            rotationChange.Y -= rotationStep.Y;
        }
    } else {
        if (rotationOffset.Y > m_unk_38) {
            m_unk_38 = getRand(-m_unk_20, m_unk_20);
            m_unk_4D = rotationOffset.Y > m_unk_38;
        } else {
            rotationChange.Y += rotationStep.Y;
        }
    }

    if (m_unk_81) {
        if (offset.Y < m_unk_6C) {
            m_unk_6C = getRand(-m_unk_54, m_unk_54);
            m_unk_81 = offset.Y > m_unk_6C;
        } else {
            positionChange.Y -= positionStep.Y;
        }
    } else {
        if (offset.Y > m_unk_6C) {
            m_unk_6C = getRand(-m_unk_54, m_unk_54);
            m_unk_81 = offset.Y > m_unk_6C;
        } else {
            positionChange.Y += positionStep.Y;
        }
    }

    if (m_unk_4E) {
        if (rotationOffset.Z < m_unk_3C) {
            m_unk_3C = getRand(-m_unk_24, m_unk_24);
            m_unk_4E = rotationOffset.Z > m_unk_3C;
        } else {
            rotationChange.Z -= rotationStep.Z;
        }
    } else {
        if (rotationOffset.Z > m_unk_3C) {
            m_unk_3C = getRand(-m_unk_24, m_unk_24);
            m_unk_4E = rotationOffset.Z > m_unk_3C;
        } else {
            rotationChange.Z += rotationStep.Z;
        }
    }

    if (m_unk_82) {
        if (offset.Z < m_unk_70) {
            m_unk_70 = getRand(-m_unk_58, m_unk_58);
            m_unk_82 = offset.Z > m_unk_70;
        } else {
            positionChange.Z -= positionStep.Z;
        }
    } else {
        if (offset.Z > m_unk_70) {
            m_unk_70 = getRand(-m_unk_58, m_unk_58);
            m_unk_82 = offset.Z > m_unk_70;
        } else {
            positionChange.Z += positionStep.Z;
        }
    }

    transform.setRotationRadians(glitch::core::vector3df((rotationChange.X + rotation.X) * glitch::core::DEGTORAD,
                                                         (rotationChange.Y + rotation.Y) * glitch::core::DEGTORAD,
                                                         (rotationChange.Z + rotation.Z) * glitch::core::DEGTORAD));
    transform.setTranslation(position + positionChange);
    camera->setRelativeTransformation(transform);
}

void CCameraShaker::ResetCameraTranslation()
{
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    transform.M[12] = m_unk_74;
    transform.M[13] = m_unk_78;
    transform.M[14] = m_unk_7C;
    transform.definitelyIdentityMatrix = false;
    camera->setRelativeTransformation(transform);
}

bool CCameraShaker::RecoilIsActive()
{
    return m_unk_C > 0;
}

CCameraShaker::CCameraShaker() throw()
{
    m_unk_0 = false;
    m_unk_4 = 0;
    m_unk_8 = false;
    m_unk_C = 0;
    m_unk_10 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_1C = 0.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = 0.0f;
    m_unk_28 = 0.0f;
    m_unk_2C = 0.0f;
    m_unk_30 = 0.0f;
    m_unk_34 = 0.0f;
    m_unk_38 = 0.0f;
    m_unk_3C = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = false;
    m_unk_4D = false;
    m_unk_4E = false;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_6C = 0.0f;
    m_unk_70 = 0.0f;
    m_unk_74 = 0.0f;
    m_unk_78 = 0.0f;
    m_unk_7C = 0.0f;
    m_unk_80 = false;
    m_unk_81 = false;
    m_unk_82 = false;
}
