#include "game/CCameraShaker.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/IDevice.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"

extern glitch::IDevice *g_device;

CCameraShaker::CCameraShaker()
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

bool CCameraShaker::RecoilIsActive()
{
    return m_unk_C > 0;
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

CCameraShaker *CCameraShaker::GetInstance()
{
    if (m_instance == 0)
        m_instance = new CCameraShaker();
    return m_instance;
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
    glitch::core::vector3df rotation = transform.getRotationDegrees();
    if (rotation.X >= 180.0f)
        rotation.X -= 360.0f;

    const float degreesToRadians = 0.017453292f;
    glitch::core::vector3df recoilRotation(
        (rotation.X + 2.1f) * degreesToRadians,
        (rotation.Y + 0.0f) * degreesToRadians,
        (rotation.Z + 0.0f) * degreesToRadians);
    transform.setRotationRadians(recoilRotation);
    camera->setRelativeTransformation(transform);
}

void CCameraShaker::UpdateRecoil(int delta)
{
    const float degreesToRadians = 0.017453292f;
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    glitch::core::matrix4 transform(camera->getRelativeTransformation(),
                                    glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df rotation = transform.getRotationDegrees();
    if (rotation.X >= 180.0f)
        rotation.X -= 360.0f;

    glitch::core::vector3df recoilRotation(
        (static_cast<float>(delta) * -0.004f + rotation.X) * degreesToRadians,
        (rotation.Y + 0.0f) * degreesToRadians,
        (rotation.Z + 0.0f) * degreesToRadians);
    transform.setRotationRadians(recoilRotation);
    camera->setRelativeTransformation(transform);
}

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
