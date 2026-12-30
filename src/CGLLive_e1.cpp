// CGLLive_e1.cpp
#include "game/CGLLive.h"
#include "game/Application.h"
#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerUser.h"
#include "game/GLXPlayerUserFriend.h"

extern "C" int XP_API_STRLEN(const char *string);
extern "C" void XP_API_MEMCPY(void *destination, const void *source, unsigned int size);
extern "C" void XP_API_MEMSET(void *memory, int value, unsigned int size);
extern "C" void XP_DEBUG_OUT(const char *format, ...);
extern char g_005284e8[];

void CGLLive::Update()
{
    static_cast<GLXPlayerLogin *>(m_unk_4)->Update();
    m_unk_8->Update();
    m_glxPlayerUserFriend->Update();
}

void CGLLive::SetOnlineState(LiveState previousState, LiveState state)
{
    m_unk_128 = state;
    m_unk_124 = previousState;
    m_unk_12C = 0;
}

void CGLLive::SetPassword(char *password)
{
    int length = XP_API_STRLEN(password);
    if (length > 16)
        length = 15;

    XP_API_MEMSET(&m_unk_38, 0, 16);
    if (length > 0)
        XP_API_MEMCPY(&m_unk_38, password, length);
}

void CGLLive::SetUserName(char *userName)
{
    int length = XP_API_STRLEN(userName);
    if (length > 15)
        length = 15;

    XP_API_MEMSET(&m_unk_28, 0, 16);
    if (length > 0)
        XP_API_MEMCPY(&m_unk_28, userName, length);
}

void CGLLive::OnNetworkError()
{
    m_unk_12C = 3;
    m_unk_130 = -2;
    m_unk_134 = -1;
    XP_DEBUG_OUT("CGLLive::OnNetworkError-- m_errorID: %d\n", -2);
}

void CGLLive::IsHandleEventSetUserState(int userState)
{
    m_unk_12C = 1;
    static_cast<GLXPlayerUser *>(m_unk_8)->sendSetUserState(userState);
}

void CGLLive::IsHandleEventGetFriendList()
{
    m_unk_12C = 1;
    m_glxPlayerUserFriend->sendGetUserFriends(0, 0);
}

void CGLLive::IsHandleEventGetLobbyServer()
{
    m_unk_12C = 1;
    static_cast<GLXPlayerLogin *>(m_unk_4)->SendGetLobbyServer();
}

bool CGLLive::IsHandleEventRegister()
{
    m_unk_12C = 1;
    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
    return login->sendRegister(&m_unk_28, &m_unk_38, m_unk_118, m_unk_11C,
                               m_unk_120, 0, true, 0, true);
}

bool CGLLive::IsHandleEventLogin()
{
    m_unk_12C = 1;

    int language = Application::GetInstance()->m_unk_88;
    const char *languageShortName =
        Application::GetInstance()->GetLanguageShortName(language);

    m_unk_130 = 0;
    XP_DEBUG_OUT("CGLLive::IsHandleEventLogin-- User: %s, Pass:%s\n",
                 &m_unk_28, &m_unk_38);

    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
    return login->SendLogin(&m_unk_28, &m_unk_38, 0, 1, 0,
                            const_cast<char *>(languageShortName), true, 0);
}

void CGLLive::OnRequestFailure(int functionId, int errorId)
{
    m_unk_134 = functionId;
    m_unk_130 = errorId;

    switch (functionId) {
    case 0x0f:
    case 0x3d:
    case 0x61:
    case 0x6b:
    case 0x6c:
        m_unk_12C = 3;
        break;
    }

    XP_DEBUG_OUT("CGLLive::OnRequestFailure-- func_id: %d, errorid: %d\n",
                 functionId, errorId);
}

void CGLLive::OnRequestTimeout(int functionId)
{
    m_unk_12C = 3;
    m_unk_130 = 0x29;
    m_unk_134 = functionId;
    XP_DEBUG_OUT("CGLLive::OnRequestTimeout-- func_id: %d, m_errorID: %d\n",
                 functionId, 0x29);
}

void CGLLive::IsHandleEventBack(bool back)
{
    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
    if (back) {
        login->Cancel();
        m_unk_128 = LIVE_STATE_11;
    } else if (m_unk_128 == LIVE_STATE_11 && login->m_unk_40) {
        login->Cancel();
    }

    LiveState previousState = m_unk_128;
    m_unk_128 = LIVE_STATE_11;
    m_unk_124 = previousState;
    m_unk_12C = 0;
}

CGLLive::~CGLLive()
{
    *reinterpret_cast<void **>(this) = g_005284e8;

    if (m_unk_4) {
        delete static_cast<GLXPlayerLogin *>(m_unk_4);
        m_unk_4 = 0;
    }
    if (m_unk_8) {
        delete m_unk_8;
        m_unk_8 = 0;
    }
    if (m_glxPlayerUserFriend) {
        delete m_glxPlayerUserFriend;
        m_glxPlayerUserFriend = 0;
    }
    if (m_unk_118) {
        delete m_unk_118;
        m_unk_118 = 0;
    }
    if (m_unk_11C) {
        delete m_unk_11C;
        m_unk_11C = 0;
    }

    m__FRIEND_LIST.Reset(0);
}
