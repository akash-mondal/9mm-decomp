#include "game/MpManager.h"
#include "game/Comms.h"
#include "functions.h"
#include "globals.h"

bool MpManager::IsLocal()
{
    Comms *comms = m_comms;
    return comms->IsLocal();
}

void MpManager::MP_EndCommunication()
{
    MP_QuitMultiplayerGame();
    Comms *comms = m_comms;
    if (comms) {
        delete comms;
        m_comms = 0;
    }
}

void MpManager::MP_ServerAddBulletEffectMessage(int value, const glitch::core::vector3df &vector3df2)
{
    m_unk_3504->addByte(0x19);
    m_unk_3504->addShort(value);
    m_unk_3504->addFloat16(vector3df2.X);
    m_unk_3504->addFloat16(vector3df2.Y);
    m_unk_3504->addFloat16(vector3df2.Z);
}
