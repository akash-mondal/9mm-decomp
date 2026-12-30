#include "game/CDoorComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

void CDoorComponent::ReInit()
{
}

void CDoorComponent::ResetComponent()
{
    m_isEnabled = 1;
    m_isOpened = 0;
    m_isLocked = 0;
}

bool CDoorComponent::IsAutoClosed()
{
    return m_isAutoClosed;
}

bool CDoorComponent::IsLocked()
{
    return m_isLocked;
}

void CDoorComponent::SetLocked(bool value)
{
    m_isLocked = value;
}

bool CDoorComponent::IsEnabled()
{
    return m_isEnabled;
}

bool CDoorComponent::IsOpened()
{
    return m_isOpened;
}

void CDoorComponent::SetAutoClosed(bool value)
{
    m_isAutoClosed = value;
}

void CDoorComponent::OnEvent(int value, const void *data)
{
}

int CDoorComponent::GetType() const
{
    return 0x2b;
}

void CDoorComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->Write(m_isOpened);
    memoryStream->Write(m_isLocked);
    memoryStream->Write(m_isEnabled);
    memoryStream->Write(m_isAutoClosed);
    memoryStream->Write(m_unk_30);
}

void CDoorComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_isOpened);
    memoryStream->Read(m_isLocked);
    memoryStream->Read(m_isEnabled);
    memoryStream->Read(m_isAutoClosed);
    memoryStream->Read(m_unk_30);
}
