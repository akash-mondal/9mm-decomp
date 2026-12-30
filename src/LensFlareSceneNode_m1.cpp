#include "game/LensFlareSceneNode.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"

void LensFlareSceneNode::render(void *)
{
    glitch::scene::CSceneManager *sceneManager = m_sceneManager;
    if (!sceneManager->m_cameraSceneNode || !sceneManager->m_unk_14) {
        return;
    }

    glitch::core::vector3df camPos = sceneManager->m_cameraSceneNode->getAbsolutePosition();
    glitch::core::vector3df nodePos = getAbsolutePosition();

    float diffX = camPos.X - nodePos.X;
    float diffY = camPos.Y - nodePos.Y;
    float diffZ = camPos.Z - nodePos.Z;
    float dist = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);

    const glitch::core::vector3df &target = sceneManager->m_cameraSceneNode->getTarget();
    glitch::core::vector3df camDir(
        target.X - camPos.X,
        target.Y - camPos.Y,
        target.Z - camPos.Z);
    camDir.normalize();

    glitch::core::vector3df currentPos = getAbsolutePosition();
    glitch::core::vector3df flareVec(
        (dist * camDir.X + camPos.X) - currentPos.X,
        (dist * camDir.Y + camPos.Y) - currentPos.Y,
        (dist * camDir.Z + camPos.Z) - currentPos.Z);
    float flareDist = __builtin_sqrtf(
        flareVec.X * flareVec.X +
        flareVec.Y * flareVec.Y +
        flareVec.Z * flareVec.Z);
    flareVec.normalize();

    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        float offset = flareDist * m_unk_154[i];
        glitch::core::vector3df billPos(
            offset * flareVec.X,
            offset * flareVec.Y,
            offset * flareVec.Z);
        m_unk_13C[i]->setPosition(billPos);
    }
}
