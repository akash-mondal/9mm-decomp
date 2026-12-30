#include "game/FlashManager.h"
#include "game/Application.h"
#include "functions.h"
#include "globals.h"

float FlashManager::GetCurrSizeReduction() const
{
    if (Application::GetInstance()->m_unk_88 != 5 && Application::GetInstance()->m_unk_88 != 6 && Application::GetInstance()->m_unk_88 != 9) {
        return 1.0f;
    }
    return m_unk_1C8[Application::GetInstance()->m_unk_88];
}
