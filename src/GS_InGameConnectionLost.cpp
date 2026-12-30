#include "game/GS_InGameConnectionLost.h"
#include "functions.h"
#include "globals.h"
#include "game/gxGameState.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

bool GS_InGameConnectionLost::isKindOf(int value)
{
    return value == 0x2e;
}

void GS_InGameConnectionLost::Pause()
{
}

void GS_InGameConnectionLost::Resume()
{
}

void GS_InGameConnectionLost::Render()
{
    GetParent(0)->Render();
}

GS_InGameConnectionLost::~GS_InGameConnectionLost()
{
}

GS_InGameConnectionLost::GS_InGameConnectionLost()
{
    m_unk_10 = 0x16;
}

void GS_InGameConnectionLost::Update()
{
    if (m_unk_14 <= 0) {
        gxGameState *a_gxGameState = GetParent(0);
        a_gxGameState->Update();
        m_unk_14 = m_unk_14 + 1;
    }
}

extern "C" int ActivateStatusBar(...);

void GS_InGameConnectionLost::Release()
{
    glitch::core::vector3d<float> a_vector3d;
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    a_vector3d.X = 0.0f;
    a_vector3d.Y = 0.0f;
    a_vector3d.Z = 0.0f;
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play("sfx_dealer_int_wrong_answer", a_vector3d, 0, 0);
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager *mpManager2 = *mpManager;
    if (!mpManager2->IsMultiplayerGame()) {
        if (!*voxSoundManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*voxSoundManager)->ResumeAllSounds();
    }
    FlashManager *flashManager = FlashManager::GetInstance();
    if (flashManager->GetDepth() >= 1) {
        FlashManager::GetInstance()->PopMenu(0);
    }
    ActivateStatusBar(0);
}
