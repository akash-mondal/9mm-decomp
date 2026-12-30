#include "game/TTarget.h"

extern int *g_005146a8;
extern int *g_005146c8;

TTarget::TTarget()
{
    m_unk_8 = NULL;
    m_unk_C = NULL;
    m_unk_10 = NULL;
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_1C = 0.0f;
    m_unk_20 = 0.0f;
    m_unk_24 = 0.0f;
    m_unk_28 = 0.0f;
    m_unk_2C = NULL;
    m_unk_30 = NULL;
    m_unk_34 = NULL;
    m_unk_4C = *g_005146c8 / 2;
    m_unk_50 = *g_005146a8 / 2;
    m_unk_54 = 0;
    m_unk_0 = NULL;
    m_unk_4 = 3.4028235e+38f;
    m_unk_38 = 1.0f;
    m_unk_3C = 1.0f;
    m_unk_44 = -1.0f;
    m_unk_48 = 0;
    m_collisionBody = NULL;
}
