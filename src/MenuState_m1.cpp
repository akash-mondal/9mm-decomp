// MenuState_m1.cpp
#include "game/MenuState.h"
#include "game/Application.h"
#include "game/CLevel.h"
#include "game/CWeaponManager.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/FlashSlider.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/XPlayerManager.h"
#include "glitch/core/rect.h"
#include <cstdio>
#include <string>

namespace Menus {
struct MainMenuConfirm {
    void SetConfirmActionType(int);
    void ShowConfirmText();
};
}

extern "C" FlashEventManager *fn_0004874f();
extern "C" bool MP_IsWLanEnabled();

struct CGLLiveLite {
    virtual ~CGLLiveLite();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void IsHandleEventBack(bool); // +0x38
};

static inline void AssertSingleton(const void *ptr, int line, const char *file)
{
    if (!ptr)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
}

void MenuState::GotFocus()
{
    m_unk_C0 = true;
    int widgetIdCount = static_cast<int>(m_unk_90.size());
    bool animsEnabled = FlashManager::GetInstance()->AreAnimsEnabled();

    for (int i = 0; i < FlashManager::GetInstance()->GetWidgetsCount(); ++i) {
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(i);
        if (!widget->IsVisible())
            continue;

        bool found = false;
        for (int j = 0; j < widgetIdCount; ++j) {
            if (m_unk_90[j] == i) {
                widget->Enable();
                found = true;
                break;
            }
        }
        if (found)
            continue;

        if (IsModal())
            widget->Disable();
        else if (widget->AutoHide())
            widget->Hide(animsEnabled);
    }

    for (int i = 0; i < widgetIdCount; ++i) {
        int widgetId = m_unk_90[i];
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(widgetId);
        if (!widget->IsVisible())
            widget->Show();
    }

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        fn_0004874f()->Add(obj);

        FlashEventableObject *cur = m_unk_5C[i];
        if (cur->m_unk_8 == 0x10
            && CLevel::GetLevel()
            && CLevel::GetLevel()->m_weaponManager
            && CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()
            && !CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper()) {
            m_unk_5C[i]->SetState(4);
        } else {
            FlashEventableObject *item = m_unk_5C[i];
            int state = static_cast<int>(item->m_unk_4);
            if (state != 1 && state != 4)
                state = 0;
            item->SetState(1);
            m_unk_5C[i]->SetState(state);
        }
    }
}

bool MenuState::UpdateLobbyConnectionStatus()
{
    AssertSingleton(XPlayerManager::Singleton, 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    if (!XPlayerManager::Singleton->m_unk_4)
        return true;

    int status = reinterpret_cast<int *>(XPlayerManager::Singleton->m_unk_4)[0x52];
    bool wlanEnabled = MP_IsWLanEnabled();

    int actionType;
    if (wlanEnabled && status == 0x4050) {
        actionType = 0x13;
    } else if (!wlanEnabled || (status >= 0x28 && status <= 0x29) || status == 0x32 || status == -2) {
        actionType = 0x14;
    } else {
        return false;
    }

    AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
    MpManager::Singleton->m_unk_4D9 = false;
    Application::GetInstance()->m_unk_7C = 0;

    AssertSingleton(XPlayerManager::Singleton, 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    if (XPlayerManager::Singleton->IsAvailable()) {
        AssertSingleton(XPlayerManager::Singleton, 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        CGLLiveLite *live = reinterpret_cast<CGLLiveLite *>(XPlayerManager::Singleton->m_cglLive);
        if (live)
            live->IsHandleEventBack(true);
    }

    FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
    FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(actionType);
    FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
    return true;
}

void MenuState::TakeBounds()
{
    glitch::core::recti bounds(0, 0, 0, 0);

    bool allOk = true;
    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        if (obj->m_unk_C == 6) {
            glitch::core::recti bgBounds(0, 0, 0, 0);
            FlashSlider *slider = static_cast<FlashSlider *>(obj);
            if (slider->GetCharacter().GetBounds(bounds) && slider->GetCharacterBG().GetBounds(bgBounds)) {
                bgBounds.m_unk_4 = bounds.m_unk_4;
                bgBounds.m_unk_C = bounds.m_unk_C;
                slider->SetBounds(bgBounds);
            } else {
                allOk = false;
            }
        } else if (obj->m_unk_C != 2) {
            FlashButton *button = static_cast<FlashButton *>(obj);
            if (button->m_unk_10) {
                std::string name(button->m_unk_14.GetName());
                name = name.substr(4, name.size() - 4);
                name.append("_hitzone");
                FlashManager::GetInstance()->SetVisible(name.c_str(), false, false);
                if (FlashManager::GetInstance()->GetBounds(bounds, name.c_str())) {
                    int posX = 0;
                    int posY = 0;
                    button->m_unk_14.GetPosition(posX, posY);
                    bounds.m_unk_0 += posX;
                    bounds.m_unk_4 += posY;
                    bounds.m_unk_8 += posX;
                    bounds.m_unk_C += posY;
                    button->SetBounds(bounds);
                } else {
                    allOk = false;
                }
            } else {
                if (button->m_unk_14.GetBounds(bounds))
                    button->SetBounds(bounds);
                else
                    allOk = false;
            }
        }
    }

    if (allOk) {
        m_unk_A0 = true;
        OnBoundsTaken();
    }
}
