#include "glitch/ps/PSConstants.h"
#include "game/GyroscopeBase.h"
#include "game/GyroscopeControl.h"



void GyroscopeBase::update(float)
{
    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    m_unk_24 = m_unk_C;
    m_unk_34 = m_unk_C;
    m_unk_28 = m_unk_C;
    m_unk_40 = m_unk_44;
    m_unk_48 = m_unk_4C;
    m_unk_50 = m_unk_54;
}

GyroscopeBase::~GyroscopeBase()
{
}

void GyroscopeBase::RegisterForEvents(GyroscopeControl *control)
{
    m_gyroscopeControl = control;
}

void GyroscopeBase::moved(float a1, float a2, float a3, float a4, float a5, float a6)
{
    const float previous44 = m_unk_44;
    m_unk_40 = previous44;
    const float previous4C = m_unk_4C;
    m_unk_48 = previous4C;
    const float previous54 = m_unk_54;
    m_unk_50 = previous54;
    m_unk_4C = a4;
    m_unk_44 = a5;
    m_unk_54 = a6;

    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    m_unk_24 = m_unk_C;
    m_unk_4 = a1;
    m_unk_8 = a2;
    m_unk_C = a3;
    m_unk_10 = a1 - m_unk_1C;
    m_unk_14 = a2 - m_unk_20;
    m_unk_18 = a3 - m_unk_24;

    if (m_gyroscopeControl)
    {
        m_gyroscopeControl->onEvent(
            a1, a2, a3, a5 - previous44, a4 - previous4C, a6 - previous54);
    }
}

GyroscopeBase::GyroscopeBase()
{
    m_unk_C = 0.0f;
    m_unk_8 = 0.0f;
    m_unk_4 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_10 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_1C = 0.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = 0.0f;
    m_unk_34 = 0.0f;
    m_unk_28 = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_50 = 0.0f;
    m_gyroscopeControl = NULL;
}
