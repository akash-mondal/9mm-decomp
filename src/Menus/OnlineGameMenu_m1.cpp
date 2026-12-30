#include "game/FlashCharacter.h"
#include "Menus/OnlineGameMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/XPlayerManager.h"
#include "game/COnline.h"
#include "game/CGLLive.h"
#include "game/GLXPlayerLogin.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/CGameSettings.h"
#include "game/MpManager.h"
#include "glitch/video/ITexture.h"

namespace glitch {
inline void intrusive_ptr_add_ref(IReferenceCounted *object) { ++object->m_refCounter; }
inline void intrusive_ptr_release(IReferenceCounted *object) { object->drop(); }
}

void GXCharToChar(char *, const char *, bool);
void FormatNumber(char *, int, int, bool);

extern FlashEventManager *fn_00146cab();

static XPlayerManager *GetXPlayerManager()
{
    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    return XPlayerManager::Singleton;
}

namespace Menus {

int OnlineGameMenu::LocalizePage()
{
    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[161], false);
    FlashManager::GetInstance()->SetText("txt_online_title", text, false);
    FlashManager::GetInstance()->SetVisible("txt_online_title", true, false);
    const int stringIds[] = {761, 809, 759, 760, 607, 1275};
    const int characters[] = {2, 4, 6, 8, 10, 13};
    for (unsigned int index = 0; index < 6; ++index) {
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringIds[index]], false);
        m_unk_C4[characters[index]].SetText(text, true);
        m_unk_C4[characters[index]].SetVisible(true);
    }
    return 0;
}

int OnlineGameMenu::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *object = m_unk_5C[index];
        fn_00146cab()->Add(object);
    }
    fn_00146cab()->SetHandler(this);
    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(GetXPlayerManager()->m_cglLive->m_unk_4);
    if (!login->m_unk_40)
        printf("assert %s failed(%d) %s\n",
               "GetXPlayerManager()->m_cGLLive->GetLoginPointer()->IsLoggedIn()", 76,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/Online/OnlineGameMenu.cpp");
    m_unk_C1 = false;
    boost::intrusive_ptr<glitch::video::ITexture> avatar =
        static_cast<XPlayerLeaderBoard *>(GetXPlayerManager()->m_online->m_unk_4)->getCurrentPlayerLeaderboardAvatar();
    if (avatar)
        FlashManager::GetInstance()->SubstituteTexture("avatar", avatar);
    if (Application::GetInstance()->m_unk_7C == 2)
        m_unk_C1 = true;
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_4 = false;
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_68 = 0;
    return 0;
}

void OnlineGameMenu::SetPlayerLevel(int level)
{
    std::string text;
    char buffer[512];
    CStrings* strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[758], false);
    text = buffer;
    text.append(" ");
    text.append(IntToString(level));
    m_unk_C4[1].SetText(text.c_str(), true);
    m_unk_C4[1].SetVisible(true);
}

}
