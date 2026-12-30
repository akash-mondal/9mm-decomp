#include "Menus/IgmCheatsMenu.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSwitchButtonCopSt.h"

extern FlashEventManager *fn_0005468d();

static CGameSettings *GetGameSettings()
{
    if (CGameSettings::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                    "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

namespace Menus {

void IgmCheatsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("widgetIGM", true, false);
    fm->SetVisible("mc_objectivesbg", true, false);
    fm->SetVisible("btn_restart", false, false);
    fm->SetVisible("btn_mainmenu", false, false);
    fm->SetVisible("btn_armory", false, false);
    fm->SetVisible("btn_score", false, false);
    fm->SetVisible("btn_objective", false, false);
    fm->SetVisible("btn_shop", false, false);

    int i = 0;
    while (m_unk_5C.size() > i) {
        if (m_unk_5C[i]->m_unk_C == 0xb) {
            static_cast<FlashSwitchButtonCopSt *>(m_unk_5C[i])->PrepSwitcher();
        }
        ++i;
    }

    fn_0005468d()->SetHandler(this);
}

}
