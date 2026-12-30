#include "game/GLXPlayerPing.h"
#include "game/CIPhoneSocket.h"
#include <arpa/inet.h>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <unistd.h>

extern "C" unsigned int XP_API_GET_TIME();
extern "C" char *XP_API_STRNEW(const char *str);
extern "C" void XP_DEBUG_OUT(const char *fmt, ...);

struct PingTimer
{
    int m_startTime;
    int m_interval;
};

bool GLXPlayerPing::Kernel()
{
    int state = m_unk_24;

    if (state == 2) {
        struct hostent *host = reinterpret_cast<struct hostent *>(m_ciPhoneSocket->GetHostByName(m_unk_C));
        if (host) {
            struct sockaddr_in addr;
            addr.sin_family = AF_INET;
            addr.sin_port = 0;
            addr.sin_addr.s_addr = 0;
            for (unsigned int i = 0; i < sizeof(addr.sin_zero); ++i) {
                addr.sin_zero[i] = 0;
            }
            std::memcpy(&addr.sin_addr, host->h_addr_list[0], static_cast<size_t>(host->h_length));
            if (m_unk_10) {
                delete m_unk_10;
                m_unk_10 = 0;
            }
            m_unk_10 = XP_API_STRNEW(inet_ntoa(addr.sin_addr));
            state = 3;
        }
    }

    if (state == 3) {
        if (SendEchoRequest() < 0) {
            m_unk_1C = -1;
            PingTimer *cooldown = reinterpret_cast<PingTimer *>(m_unk_2C);
            cooldown->m_startTime = static_cast<int>(XP_API_GET_TIME());
            m_unk_24 = 5;
        } else {
            m_unk_24 = 4;
            PingTimer *timeout = reinterpret_cast<PingTimer *>(m_unk_28);
            timeout->m_startTime = static_cast<int>(XP_API_GET_TIME());
            state = 4;
        }
    }

    if (state == 4) {
        int res = WaitForEchoReply(m_ciPhoneSocket->m_socket);
        if (res < 0) {
            m_unk_1C = -1;
            PingTimer *cooldown = reinterpret_cast<PingTimer *>(m_unk_2C);
            cooldown->m_startTime = static_cast<int>(XP_API_GET_TIME());
            m_unk_24 = 5;
        } else if (res == 0) {
            PingTimer *timeout = reinterpret_cast<PingTimer *>(m_unk_28);
            int now = static_cast<int>(XP_API_GET_TIME());
            if (now - timeout->m_startTime >= timeout->m_interval) {
                XP_DEBUG_OUT("TimeOut\n");
                PingTimer *cooldown = reinterpret_cast<PingTimer *>(m_unk_2C);
                cooldown->m_startTime = static_cast<int>(XP_API_GET_TIME());
                m_unk_24 = 3;
                m_unk_1C = -2;
            }
        } else if (RecvEchoReply() >= 0) {
            PingTimer *cooldown = reinterpret_cast<PingTimer *>(m_unk_2C);
            cooldown->m_startTime = static_cast<int>(XP_API_GET_TIME());
            m_unk_24 = 5;
        }
    } else if (state == 5) {
        PingTimer *cooldown = reinterpret_cast<PingTimer *>(m_unk_2C);
        int now = static_cast<int>(XP_API_GET_TIME());
        if (now - cooldown->m_startTime >= cooldown->m_interval) {
            m_unk_24 = 3;
        }
    }

    usleep(1000);
    return false;
}
