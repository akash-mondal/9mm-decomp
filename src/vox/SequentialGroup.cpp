#include "vox/SequentialGroup.h"
#include "functions.h"
#include "globals.h"
#include "vox/SequentialGroupState.h"

void vox::SequentialGroup::SetToPreviousState()
{
    m_unk_14 = m_unk_1C;
    m_unk_18 = m_unk_20;
    m_unk_30 = m_unk_34;
}

void vox::SequentialGroup::SetState(vox::SequentialGroupState *value)
{
    m_unk_14 = value->m_unk_0;
    m_unk_18 = value->m_unk_4;
    m_unk_30 = value->m_unk_8;
    m_unk_1C = value->m_unk_C;
    m_unk_20 = value->m_unk_10;
    m_unk_34 = value->m_unk_14;
}

void vox::SequentialGroup::Reset(int value)
{
    m_unk_34 = m_unk_30;
    m_unk_30 = 0;
    m_unk_1C = m_unk_14;
    m_unk_14 = m_unk_C;
    if (!value) {
        m_unk_20 = m_unk_18;
        m_unk_18 = m_unk_10;
    }
}

void vox::SequentialGroup::GetState(vox::SequentialGroupState *sequentialGroupState)
{
    sequentialGroupState->m_unk_0 = m_unk_14;
    sequentialGroupState->m_unk_4 = m_unk_18;
    sequentialGroupState->m_unk_8 = m_unk_30;
    sequentialGroupState->m_unk_C = m_unk_1C;
    sequentialGroupState->m_unk_10 = m_unk_20;
    sequentialGroupState->m_unk_14 = m_unk_34;
}

void vox::SequentialGroup::SetState(vox::SequentialGroup &value)
{
    m_unk_4 = value.m_unk_4;
    m_unk_C = value.m_unk_C;
    m_unk_10 = value.m_unk_10;
    m_unk_14 = value.m_unk_14;
    m_unk_18 = value.m_unk_18;
    m_unk_1C = value.m_unk_1C;
    m_unk_20 = value.m_unk_20;
    m_unk_8 = value.m_unk_8;
    m_unk_30 = value.m_unk_30;
    m_unk_34 = value.m_unk_34;
}

int vox::SequentialGroup::GetGroupElementPosition()
{
    if (!m_unk_18 || !m_unk_14) {
        return -1;
    }
    int number = m_unk_30;
    m_unk_34 = number;
    m_unk_30 = number + 1;
    int *items = &*m_unk_24.begin();
    if (((reinterpret_cast<int>(&*m_unk_24.end()) - reinterpret_cast<int>(items)) >> 2) <= (number + 1)) {
        m_unk_30 = 0;
        m_unk_1C = m_unk_14;
        m_unk_14 = m_unk_14 - 1;
    }
    m_unk_20 = m_unk_18;
    m_unk_18 = m_unk_18 - 1;
    return items[number];
}
