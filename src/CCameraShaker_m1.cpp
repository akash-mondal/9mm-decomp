#include "glitch/core/vector3d.h"
#include "glitch/core/CMatrix4.h"
#include "game/CCameraShaker.h"
#include "glitch/IDevice.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CCameraSceneNode.h"

extern glitch::IDevice *g_device;
float getRand(float, float);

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
