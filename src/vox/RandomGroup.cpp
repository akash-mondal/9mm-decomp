#include "vox/RandomGroup.h"
#include "vox/RandomGroupState.h"
#include "functions.h"
#include "globals.h"

void vox::RandomGroup::GetState(vox::RandomGroupState *randomGroupState)
{
    randomGroupState->m_unk_0 = m_unk_14;
    randomGroupState->m_unk_4 = m_unk_18;
    randomGroupState->m_unk_8 = m_unk_44;
    randomGroupState->m_unk_C = m_unk_48;
    randomGroupState->m_unk_10 = m_unk_4C;
    randomGroupState->m_unk_24 = &m_unk_24;
    randomGroupState->m_unk_28 = &m_unk_30;
    randomGroupState->m_unk_14 = m_unk_1C;
    randomGroupState->m_unk_18 = m_unk_20;
    randomGroupState->m_unk_1C = m_unk_50;
    randomGroupState->m_unk_20 = m_unk_54;
}
