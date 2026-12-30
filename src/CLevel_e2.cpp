#include "game/CLevel.h"
#include "game/CComponentLevelProperties.h"
#include "game/PostEffects.h"
#include "glitch/IDevice.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector2d.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CGlobalMaterialParameterManager,
    glitch::video::detail::globalmaterialparametermanager::SEmptyBase> CGlobalMaterialParameters;

extern glitch::IDevice **g_00514658;

void CLevel::SetEffectBrightnessParams(float brightness)
{
    if (m_unk_17C != 10)
        return;

    PostEffects::EffectParamBrightness *effect =
        static_cast<PostEffects::EffectParamBrightness *>(
            static_cast<PostEffects::EffectParam *>(m_postEffects->m_unk_C[11]));
    effect->m_unk_8 = brightness > 0.1f ? brightness : 0.1f;
}

void CLevel::RemoveTarget()
{
    m_unk_19C = false;
}

float CLevel::GetFadeNear() const
{
    if (!m_componentLevelProperties)
        return 100.0f;
    return m_componentLevelProperties->m_unk_14;
}

float CLevel::GetFadeFar() const
{
    if (!m_componentLevelProperties)
        return 1000.0f;
    return m_componentLevelProperties->m_unk_18;
}

const std::deque<ReplicatedObject> &CLevel::GetReplicatedObjects() const
{
    return m_replicatedObjects;
}

CGameObject *CLevel::GetPlayer()
{
    return m_player;
}

bool CLevel::IsRestarting()
{
    return m_isRestarting;
}

void CLevel::SetRestarting(bool restarting)
{
    m_isRestarting = restarting;
}

void CLevel::SetTarget(const glitch::core::vector3df &target)
{
    m_unk_19C = true;
    m_unk_1A0 = target;
}

int CLevel::getLightsCount()
{
    return static_cast<int>(m_unk_244.size());
}

CLightComponent *CLevel::getLight(int index)
{
    return m_unk_244[index];
}

int CLevel::LoadInterface(glitch::io::IReadFile *file)
{
    int interfaceVersion = 0;
    int entryCount = 0;
    file->read(&interfaceVersion, 4);
    entryCount = static_cast<int>(file->read(&entryCount, 4));

    m_unk_324.clear();
    for (int index = 0; index < entryCount; ++index) {
        glitch::core::position2d<int> entry;
        file->read(&entry, 8);
        m_unk_324.push_back(entry);
    }

    return interfaceVersion == 0x13;
}

void CLevel::SetFogDistance(float nearDistance, float farDistance)
{
    m_unk_64 = nearDistance;
    m_unk_68 = farDistance;

    glitch::core::vector2df fogRange = {nearDistance, farDistance};
    glitch::video::IVideoDriver *driver = (*g_00514658)->m_nullDriver;
    CGlobalMaterialParameters *parameters = reinterpret_cast<CGlobalMaterialParameters *>(
        driver->m_globalMaterialParameterManager);
    parameters->setParameter(static_cast<unsigned short>(driver->m_unk_D2[0] + 2), 0, fogRange);
}

void CLevel::SetFogColor(const glitch::video::SColor &color)
{
    m_fogColor = color;

    glitch::video::IVideoDriver *driver = (*g_00514658)->m_nullDriver;
    CGlobalMaterialParameters *parameters = reinterpret_cast<CGlobalMaterialParameters *>(
        driver->m_globalMaterialParameterManager);
    parameters->setParameter(driver->m_unk_D2[0], 0, color);
}
