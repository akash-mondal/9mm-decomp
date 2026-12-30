#include "Menus/IgmShopBuyMoreCoinsMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

struct CoinItemInfo {
    std::string name;
    int m_unk_4;
};

extern CoinItemInfo *GetCoinItemInfoIGM(int index);
extern FlashEventManager *fn_0018324e();
extern void GXCharToChar(char *dst, const char *src, bool forceAscii);

static MpManager *GetMpManager()
{
    if (MpManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

namespace Menus {

void IgmShopBuyMoreCoinsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("widgetIGM", true, false);
    fm->SetVisible("mc_objectivesbg", true, false);
    fm->SetVisible("btn_invitefriends", false, false);
    fm->SetVisible("txt_invitefriends", false, false);

    char title[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const int *basePtr = reinterpret_cast<const int *>(strings);
    const char *rawTitle = reinterpret_cast<const char *>(
        basePtr[0] + *reinterpret_cast<const int *>(basePtr[1] + 0xe24));
    GXCharToChar(title, rawTitle, false);
    fm->SetText("txt_gmctitle", title, false);
    fm->SetVisible("txt_gmctitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    ShowUsername();
    SetItemTexts();

    fn_0018324e()->SetHandler(this);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_8 == 0xf7) {
            if (GetMpManager()->IsBluetooth() || GetMpManager()->IsWiFi()) {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            } else {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
            }
        }
    }
}

}
