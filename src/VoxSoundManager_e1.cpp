#include "game/VoxSoundManager.h"
#include "functions.h"
#include "globals.h"

void VoxSoundManager::SetMasterVolume(float value, float value2)
{
    m_voxEngine->SetMasterGain(value, value2);
}
