#include "game/Application.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashManager.h"
#include "glitch/core/rect.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"
#include "Menus/SummaryScreen.h"

namespace Menus {

void SetAlternativeTouchZone(FlashButton *button, const char *screen)
{
    glitch::core::recti bounds = {0, 0, 0, 0};
    FlashManager::GetInstance()->GetBounds(bounds, screen);

    int width = bounds.m_unk_8 - bounds.m_unk_0;
    int height = bounds.m_unk_C - bounds.m_unk_4;

    int x = 0;
    int y = 0;
    button->GetPos(x, y);
    x = bounds.m_unk_0 + x + (bounds.m_unk_8 - bounds.m_unk_0) / 2;
    y = bounds.m_unk_4 + y + (bounds.m_unk_C - bounds.m_unk_4) / 2;
    button->SetBounds(x, y, width, height, false);
}

void ConcatenateArmorLostMessage(std::string &message, char *textA, char *textB)
{
    if (Application::GetInstance()->m_unk_88 != 5) {
        message.assign(textB);
        message.append("\n");
        message.append(textA);
    } else {
        message.assign(textA);
        message.append("\n");
        message.append(textB);
    }
}

void OnCoinsEarned(int amount)
{
    if (FlashManager::GetInstance()->GetHud())
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->OnCoinsEarned(amount);
}

void OnArmorEquipped(int armor)
{
    if (FlashManager::GetInstance()->GetHud()) {
        HudState *hud = static_cast<HudState *>(FlashManager::GetInstance()->GetHud());
        hud->m_unk_5DC = armor;
        hud->m_unk_5E0 = false;
    }
}

void OnArmorHit()
{
    if (FlashManager::GetInstance()->GetHud()) {
        HudState *hud = static_cast<HudState *>(FlashManager::GetInstance()->GetHud());
        hud->m_unk_58C.GotoFrame("fade_in", true);
    }
}

void OnAchievementEarned(int achievement)
{
    if (FlashManager::GetInstance()->GetHud())
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->OnAchievementEarned(achievement);
}

void ShowTransactionFailedMessage(int reason)
{
    if (FlashManager::GetInstance()->ConfrimForActionMenu()) {
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(reason + 8);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }
}

void ShowTransactionSuccessfulMessage()
{
    if (FlashManager::GetInstance()->ConfrimForActionMenu()) {
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(7);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }
}

void MakeMultiplayerSummary(int level, bool online)
{
    SummaryScreen::s_bIsSingleplayerGame = false;
    SummaryScreen::s_bIsOnlineGame[0] = online;
    SummaryScreen::s_nMultiplayerLevel = level;
}

void MakeSingleplayerSummary()
{
    SummaryScreen::s_bIsSingleplayerGame = true;
}

}
