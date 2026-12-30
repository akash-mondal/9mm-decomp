#include "game/PostEffects.h"
#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

void PostEffects::DesactivateEffect()
{
    m_unk_8 = -1;
    CLevel::GetLevel()->SetDownScale(1.0f);
}

bool PostEffects::SkipDraw()
{
    PostEffects::EffectParam *effectParam;
    if (m_unk_8 == -1 || (effectParam = m_unk_C[m_unk_8], !effectParam) != 0) return 0;
    return !effectParam->NeedsSceneRedraw();
}
