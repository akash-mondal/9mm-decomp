#include "game/PostEffects.h"
#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

void PostEffects::DesactivateEffect()
{
    m_unk_8 = -1;
    CLevel::GetLevel()->SetDownScale(1.0f);
}
