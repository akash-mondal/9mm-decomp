#include "game/VoxSoundManager.h"
#include "functions.h"
#include "globals.h"

void VoxSoundManager::SetMasterVolume(float value, float value2)
{
    m_voxEngine->SetMasterGain(value, value2);
}

void VoxSoundManager::Stop(const char *text, int value)
{
    StopByHandleId(text, -1, value);
}

void VoxSoundManager::SetPlayCursor(const char *text, float value)
{
    SetPlayCursorByHandleId(text, -1, value);
}

float VoxSoundManager::GetPlayCursor(const char *text)
{
    return GetPlayCursorByHandleId(text, -1);
}

bool VoxSoundManager::IsPlaying(const char *text)
{
    return IsPlayingByHandleId(text, -1);
}

void VoxSoundManager::SetListenerPos(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3, const glitch::core::vector3df &vector3df4)
{
    m_unk_6C.X = vector3df2.X;
    m_unk_6C.Y = vector3df2.Y;
    m_unk_6C.Z = vector3df2.Z;
    m_voxEngine->Set3DListenerPosition(vector3df2.X, vector3df2.Y, vector3df2.Z);
    m_voxEngine->Set3DListenerOrientation(vector3df3.X, vector3df3.Y, vector3df3.Z, vector3df4.X, vector3df4.Y, vector3df4.Z);
}
