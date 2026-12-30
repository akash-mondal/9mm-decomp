#include "game/MpPlayer.h"
#include "game/CGameObject.h"
#include "game/IComponent.h"
#include "functions.h"
#include "globals.h"

IComponent *MpPlayer::GetRemotePlayerComponent()
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject) {
        return gameObject->GetComponent(0x22);
    }
    return 0;
}

void MpPlayer::ResetStatistics()
{
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
}
