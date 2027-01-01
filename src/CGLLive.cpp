#include "game/CGLLive.h"
#include "game/COnline.h"
#include "game/GLXPlayerMessage.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/GLXPlayerObserver.h"
#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerUser.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/GLXPlayerComponent.h"
#include "game/_FRIEND_LIST.h"
#include "game/CServerConfig.h"
#include "game/GLXPlayerSereverConfig.h"
#include "game/GLXPlayerWebComponent.h"
#include "game/XPlayerManager.h"
extern "C" int XP_API_STRLEN(const char *string);
extern "C" void XP_API_MEMCPY(void *destination, const void *source, unsigned int size);
extern "C" void XP_API_MEMSET(void *memory, int value, unsigned int size);
extern "C" void XP_DEBUG_OUT(const char *format, ...);
extern "C" void XP_API_MEMSET(void *ptr, int val, unsigned int size);
extern "C" int XP_API_STRLEN(const char *str);
extern "C" char *XP_API_STRCPY(char *dst, const char *src);
extern "C" int XP_API_STRCMP(const char *s1, const char *s2);
extern "C" int XP_API_ATOI(const char *str);
extern "C" void XP_DEBUG_OUT(const char *fmt, ...);

const char *XPlayerManager::GetGameVersion()
{
    return GLXPlayerSereverConfig::GetGameVersion();
}

void CGLLive::StartLobbyConnect()
{
    m_unk_128 = static_cast<LiveState>(1);
    m_unk_124 = static_cast<LiveState>(2);
    m_unk_12C = 0;
    IsHandleEventGetLobbyServer();
}

void COnline::OnRequestSuccess(int, char *, int)
{
}

void COnline::OnRequestFailure(int, int)
{
}

void COnline::OnRequestTimeout(int)
{
}

void COnline::OnNetworkError()
{
}

void GLXPlayerObserver::OnDownloadError(int value)
{
}

CGLLive::~CGLLive()
{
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
}

void CGLLive::OnRequestSuccess(int funcId, char *response, int len)
{
    if (funcId != 0x10) {
        m_unk_134 = funcId;
        m_unk_130 = 0;

        switch (funcId) {
        case 0x0f: {
            char *uidBuf = &m_unk_48;
            XP_API_MEMSET(uidBuf, 0, 100);
            XP_API_STRCPY(uidBuf, reinterpret_cast<const char *>(static_cast<GLXPlayerLogin *>(m_unk_4)->GetUID()));
            m_unk_AC = static_cast<GLXPlayerLogin *>(m_unk_4)->GetGGI();
            m_unk_B0 = XP_API_ATOI(static_cast<GLXPlayerLogin *>(m_unk_4)->m_unk_78);
            m_glxPlayerUserFriend->SetUID(uidBuf);
            m_unk_8->SetUID(uidBuf);
            IsHandleEventSetUserState(3);
            break;
        }
        case 0x0b:
            m_unk_128 = static_cast<LiveState>(0xb);
            m_unk_124 = static_cast<LiveState>(1);
            m_unk_12C = 0;
            IsHandleEventLogin();
            break;
        case 0x6b:
        case 0x6c: {
            XP_API_STRLEN("socket://");
            XP_API_MEMSET(pad_B4, 0, 100);
            XP_API_STRCPY(pad_B4, "socket://");
            XP_API_STRCPY(&pad_B4[XP_API_STRLEN(pad_B4)], response);
            IsHandleEventGetFriendList();
            break;
        }
        case 0x3d: {
            int count = m_glxPlayerUserFriend->GetFriendsCount();
            m__FRIEND_LIST.Reset(count);
            for (int i = 0; i < count;) {
                m__FRIEND_LIST.SetFriendName(reinterpret_cast<char *>(m_glxPlayerUserFriend->GetName(i++)));
            }
            m__FRIEND_LIST.PackFriendList();
            m_unk_12C = 2;
            break;
        }
        case 0x61:
            m_unk_12C = 2;
            break;
        case 0x46:
            if (m_unk_124 == 7) {
                m_unk_128 = static_cast<LiveState>(0xb);
                m_unk_124 = static_cast<LiveState>(8);
                m_unk_12C = 0;
            }
            break;
        case 0x65:
            if (m_unk_124 == 9) {
                m_unk_128 = static_cast<LiveState>(0xb);
                m_unk_124 = static_cast<LiveState>(10);
                m_unk_12C = 0;
            }
            break;
        case 0x3f: {
            int count = static_cast<GLXPlayerUser *>(m_unk_8)->getNumberUserGameList();
            bool found = false;
            for (int i = 0; i < count; ++i) {
                wchar_t *gameName = static_cast<GLXPlayerUser *>(m_unk_8)->getUserGameName(i);
                if (XP_API_STRCMP(reinterpret_cast<const char *>(gameName), "N.O.V.A.") == 0) {
                    found = true;
                    break;
                }
            }
            if (found) {
                m_unk_128 = static_cast<LiveState>(0xb);
                m_unk_124 = static_cast<LiveState>(4);
            } else {
                m_unk_128 = static_cast<LiveState>(0xb);
                m_unk_124 = static_cast<LiveState>(5);
            }
            m_unk_12C = 0;
            break;
        }
        default:
            break;
        }
    }

    XP_DEBUG_OUT("CGLLive::OnRequestSuccess-- func_id: %d\n", funcId);
}

void CGLLive::IsHandleEventBack(bool back)
{
    if (!back) {
        if (m_unk_128 == LIVE_STATE_11) {
            GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
            if (login->m_unk_40) {
                login->Cancel();
            }
        }
    } else {
        static_cast<GLXPlayerLogin *>(m_unk_4)->Cancel();
        m_unk_128 = LIVE_STATE_11;
    }

    LiveState previousState = m_unk_128;
    m_unk_128 = LIVE_STATE_11;
    m_unk_124 = previousState;
    m_unk_12C = 0;
}

void CGLLive::OnRequestTimeout(int functionId)
{
    m_unk_12C = 3;
    m_unk_130 = 0x29;
    m_unk_134 = functionId;
    XP_DEBUG_OUT("CGLLive::OnRequestTimeout-- func_id: %d, m_errorID: %d\n",
                 functionId, 0x29);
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

bool CGLLive::IsHandleEventRegister()
{
    m_unk_12C = 1;
    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(m_unk_4);
    return login->sendRegister(&m_unk_28, &m_unk_38, m_unk_118, m_unk_11C,
                               m_unk_120, 0, true, 0, true);
}

void CGLLive::IsHandleEventGetLobbyServer()
{
    m_unk_12C = 1;
    static_cast<GLXPlayerLogin *>(m_unk_4)->SendGetLobbyServer();
}

void CGLLive::IsHandleEventGetFriendList()
{
    m_unk_12C = 1;
    m_glxPlayerUserFriend->sendGetUserFriends(0, 0);
}

void CGLLive::IsHandleEventSetUserState(int userState)
{
    m_unk_12C = 1;
    static_cast<GLXPlayerUser *>(m_unk_8)->sendSetUserState(userState);
}

void CGLLive::OnNetworkError()
{
    m_unk_12C = 3;
    m_unk_130 = -2;
    m_unk_134 = -1;
    XP_DEBUG_OUT("CGLLive::OnNetworkError-- m_errorID: %d\n", -2);
}

bool CServerConfig::Configure()
{
    if (!m_unk_8) {
        char version[32];
        Application::GetInstance()->GetVersion(version);

        GLXPlayerSereverConfig *serverConfig = new GLXPlayerSereverConfig(version, 0);
        m_unk_8 = serverConfig;
        serverConfig->RegisterObserver(this);
    }

    int result;
    static_cast<GLXPlayerSereverConfig *>(m_unk_8)->SendGetServerConfig(result);
    if (result == 1) {
        m_unk_4 = 2;
        return true;
    }

    m_unk_4 = 1;
    return false;
}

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

void CGLLive::SetUserName(char *userName)
{
    int length = XP_API_STRLEN(userName);
    if (length > 15)
        length = 15;

    XP_API_MEMSET(&m_unk_28, 0, 16);
    if (length > 0)
        XP_API_MEMCPY(&m_unk_28, userName, length);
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

COnline::COnline(char *uid, int ggi)
{
    m_unk_4 = new XPlayerLeaderBoard();
    m_unk_4->RegisterObserver(this);
    m_unk_4->SetUID(uid);
    m_unk_4->SetGGI(ggi);

    m_unk_8 = new GLXPlayerMessage();
    m_unk_8->RegisterObserver(this);
    m_unk_8->SetUID(uid);
    m_unk_8->SetGGI(ggi);
}

CServerConfig::~CServerConfig()
{
    if (m_unk_8) {
        delete m_unk_8;
        m_unk_8 = 0;
    }
}

COnline::~COnline()
{
    if (m_unk_4) {
        delete m_unk_4;
        m_unk_4 = 0;
    }
    if (m_unk_8) {
        delete m_unk_8;
        m_unk_8 = 0;
    }
}

bool XPlayerManager::IsLessThanMinVersion()
{
    CServerConfig *serverConfig = m_serverConfig;
    if (serverConfig != 0 && !serverConfig->m_unk_4) {
        return serverConfig->m_unk_C == 0x65;
    }
    return 0;
}

void COnline::Update()
{
    m_unk_4->Update();
    m_unk_8->Update();
}

void CGLLive::SetOnlineState(LiveState previousState, LiveState state)
{
    m_unk_128 = state;
    m_unk_124 = previousState;
    m_unk_12C = 0;
}

void CGLLive::Update()
{
    static_cast<GLXPlayerLogin *>(m_unk_4)->Update();
    m_unk_8->Update();
    m_glxPlayerUserFriend->Update();
}

void CServerConfig::OnRequestFailure(int funcId, int errorCode)
{
    switch (funcId) {
    case 1:
        m_unk_C = errorCode;
        m_unk_4 = 0;
        break;
    }
}

void CServerConfig::OnRequestSuccess(int funcId, char *response, int length)
{
    switch (funcId) {
    case 1:
        m_unk_C = 0;
        m_unk_4 = 2;
        break;
    }
}

void CServerConfig::OnRequestTimeout(int requestId)
{
    if (requestId == 1) {
        m_unk_4 = 0;
        m_unk_C = 41;
    }
}

void CServerConfig::OnNetworkError()
{
    m_unk_4 = 0;
    m_unk_C = -2;
}

void CServerConfig::Update()
{
    if (m_unk_8) {
        m_unk_8->Update();
        if (m_unk_4 == 2 && m_unk_8) {
            delete m_unk_8;
            m_unk_8 = 0;
        }
    }
}
