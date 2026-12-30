#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"

bool MpManager::MP_IsPlayerAssigned(int value)
{
    return MP_GetPlayerDetailsForPlayerId(value)[0x15] != 0xff;
}

void MpManager::InitPostEffect()
{
    CLevel::GetLevel()->StartPostEffect(6);
    CLevel::GetLevel()->SetEffectDesaturateParams(0.5f);
}

void MpManager::MP_UpdatePlayerVisibility()
{
    CLevel *level = CLevel::GetLevel();
    bool ok = level->GetPlayer()->IsDead();
    FlashManager *flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->UpdateMpTargetVisibility(!ok);
}

void MpManager::MP_AddEnablePlayer(int value)
{
    m_unk_3504->addByte(0x2b);
    m_unk_3504->addByte(value);
}

void MpManager::MP_AddStartJumpMessage(const glitch::core::vector2df &vector2df2, int value)
{
    m_unk_3504->addByte(0x1a);
    m_unk_3504->addByte(value);
    m_unk_3504->addFloat16(vector2df2.X);
    m_unk_3504->addFloat16(vector2df2.Y);
}
