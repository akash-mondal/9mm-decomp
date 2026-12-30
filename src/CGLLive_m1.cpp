#include "game/CGLLive.h"
#include "game/GLXPlayerComponent.h"
#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerUser.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/_FRIEND_LIST.h"

extern "C" void XP_API_MEMSET(void *ptr, int val, unsigned int size);
extern "C" int XP_API_STRLEN(const char *str);
extern "C" char *XP_API_STRCPY(char *dst, const char *src);
extern "C" int XP_API_STRCMP(const char *s1, const char *s2);
extern "C" int XP_API_ATOI(const char *str);
extern "C" void XP_DEBUG_OUT(const char *fmt, ...);

CGLLive::CGLLive()
{
    m__FRIEND_LIST.m_unk_0 = 0;
    m__FRIEND_LIST.m_unk_4 = 0;
    m__FRIEND_LIST.m_unk_8 = 0;
    m__FRIEND_LIST.m_unk_C = 0;
    m__FRIEND_LIST.m_unk_10 = 0;
    m__FRIEND_LIST.m_unk_14 = 0;

    m_unk_118 = 0;
    m_unk_11C = 0;
    m_unk_120 = false;
    m_unk_124 = static_cast<LiveState>(0xb);
    m_unk_128 = static_cast<LiveState>(0xb);
    m_unk_12C = 0;

    GLXPlayerLogin *login = new GLXPlayerLogin();
    m_unk_4 = login;
    login->RegisterObserver(this);

    GLXPlayerUser *user = new GLXPlayerUser();
    m_unk_8 = user;
    user->RegisterObserver(this);

    GLXPlayerUserFriend *userFriend = new GLXPlayerUserFriend();
    m_glxPlayerUserFriend = userFriend;
    userFriend->RegisterObserver(this);

    XP_API_MEMSET(&m_unk_28, 0, 0x10);
    XP_API_MEMSET(&m_unk_38, 0, 0x10);
    XP_API_MEMSET(&m_unk_48, 0, 100);
}

void CGLLive::OnRequestSuccess(int funcId, char *response, int len)
{
    if (funcId == 0x10) {
        XP_DEBUG_OUT("CGLLive::OnRequestSuccess-- func_id: %d\n", funcId);
        return;
    }

    m_unk_134 = funcId;
    m_unk_130 = 0;

    switch (funcId) {
    case 0x0b:
        m_unk_128 = static_cast<LiveState>(0xb);
        m_unk_124 = static_cast<LiveState>(1);
        m_unk_12C = 0;
        IsHandleEventLogin();
        break;
    case 0x0f: {
        char *uidBuf = &m_unk_48;
        XP_API_MEMSET(uidBuf, 0, 100);
        GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
        XP_API_STRCPY(uidBuf, reinterpret_cast<const char *>(login->GetUID()));
        m_unk_AC = login->GetGGI();
        m_unk_B0 = XP_API_ATOI(login->m_unk_78);
        m_glxPlayerUserFriend->SetUID(uidBuf);
        m_unk_8->SetUID(uidBuf);
        IsHandleEventSetUserState(3);
        break;
    }
    case 0x3d: {
        int count = m_glxPlayerUserFriend->GetFriendsCount();
        m__FRIEND_LIST.Reset(count);
        for (int i = 0; i < count; ++i) {
            m__FRIEND_LIST.SetFriendName(reinterpret_cast<char *>(m_glxPlayerUserFriend->GetName(i)));
        }
        m__FRIEND_LIST.PackFriendList();
        m_unk_12C = 2;
        break;
    }
    case 0x3f: {
        GLXPlayerUser *user = static_cast<GLXPlayerUser *>(m_unk_8);
        int count = user->getNumberUserGameList();
        bool found = false;
        for (int i = 0; i < count; ++i) {
            wchar_t *gameName = user->getUserGameName(i);
            if (XP_API_STRCMP(reinterpret_cast<const char *>(gameName), "N.O.V.A.") == 0) {
                m_unk_128 = static_cast<LiveState>(0xb);
                m_unk_124 = static_cast<LiveState>(4);
                m_unk_12C = 0;
                found = true;
                break;
            }
        }
        if (!found) {
            m_unk_128 = static_cast<LiveState>(0xb);
            m_unk_124 = static_cast<LiveState>(5);
            m_unk_12C = 0;
        }
        break;
    }
    case 0x46:
        if (m_unk_124 == 7) {
            m_unk_128 = static_cast<LiveState>(0xb);
            m_unk_124 = static_cast<LiveState>(8);
            m_unk_12C = 0;
        }
        break;
    case 0x61:
        m_unk_12C = 2;
        break;
    case 0x65:
        if (m_unk_124 == 9) {
            m_unk_128 = static_cast<LiveState>(0xb);
            m_unk_124 = static_cast<LiveState>(10);
            m_unk_12C = 0;
        }
        break;
    case 0x6b:
    case 0x6c: {
        XP_API_STRLEN("socket://");
        XP_API_MEMSET(pad_B4, 0, 100);
        XP_API_STRCPY(pad_B4, "socket://");
        XP_API_STRCPY(pad_B4 + XP_API_STRLEN(pad_B4), response);
        IsHandleEventGetFriendList();
        break;
    }
    default:
        break;
    }

    XP_DEBUG_OUT("CGLLive::OnRequestSuccess-- func_id: %d\n", funcId);
}
