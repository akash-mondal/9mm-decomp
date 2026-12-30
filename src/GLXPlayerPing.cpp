// GLXPlayerPing.cpp
#include "game/GLXPlayerPing.h"
#include "game/CIPhoneSocket.h"
#include "game/GLXPlayerSocketFactory.h"
#include <arpa/inet.h>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <unistd.h>

extern "C" {
int XP_API_GET_TIME();
char *XP_API_STRNEW(const char *text);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_DEBUG_OUT(const char *format, ...);
}

namespace {

enum PingState {
    PING_FINISHED = 1,
    PING_RESOLVE,
    PING_SEND,
    PING_WAIT,
    PING_PAUSE
};

enum { ICMP_REPLY = 0, ICMP_REQUEST = 8, ECHO_DATA_SIZE = 32, TIMER_INTERVAL = 5000 };

struct IpHeader {
    unsigned char m_versionAndLength;
    unsigned char m_typeOfService;
    unsigned short m_totalLength;
    unsigned short m_identification;
    unsigned short m_fragment;
    unsigned char m_timeToLive;
    unsigned char m_protocol;
    unsigned short m_checksum;
    in_addr m_source;
    in_addr m_destination;
};

struct EchoRequest {
    unsigned char m_type;
    unsigned char m_code;
    unsigned short m_checksum;
    unsigned short m_id;
    unsigned short m_sequence;
    int m_reserved;
    int m_time;
    char m_data[ECHO_DATA_SIZE];
};

struct EchoReply {
    IpHeader m_ip;
    EchoRequest m_echo;
    char m_rest[256];
};

inline unsigned short InternetChecksum(unsigned short *words, int size)
{
    int sum = 0;
    while (size > 1) {
        sum += *words++;
        size -= 2;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum += sum >> 16;
    return ~sum;
}

}

int GLXPlayerPing::Prepare()
{
    if (!m_unk_C || m_unk_14 < 0 || !m_ciPhoneSocket->CreateIcmpSocket())
        return -1;
    m_unk_24 = PING_RESOLVE;
    return 0;
}

bool GLXPlayerPing::Kernel()
{
    switch (m_unk_24) {
    case PING_RESOLVE: {
        hostent *host = reinterpret_cast<hostent *>(m_ciPhoneSocket->GetHostByName(m_unk_C));
        if (!host)
            break;
        sockaddr_in address = {0};
        address.sin_family = AF_INET;
        memcpy(&address.sin_addr, host->h_addr_list[0], host->h_length);
        if (m_unk_10) {
            delete m_unk_10;
            m_unk_10 = 0;
        }
        m_unk_10 = XP_API_STRNEW(inet_ntoa(address.sin_addr));
    }
    case PING_SEND:
        if (SendEchoRequest() < 0) {
            m_unk_1C = -1;
            m_unk_2C->Start();
            m_unk_24 = PING_PAUSE;
            break;
        }
        m_unk_24 = PING_WAIT;
        m_unk_28->Start();
    case PING_WAIT: {
        int ready = WaitForEchoReply(m_ciPhoneSocket->m_socket);
        if (ready < 0) {
            m_unk_1C = -1;
            m_unk_2C->Start();
            m_unk_24 = PING_PAUSE;
        } else if (ready == 0) {
            if (m_unk_28->IsExpired()) {
                XP_DEBUG_OUT("TimeOut\n");
                m_unk_2C->Start();
                m_unk_24 = PING_SEND;
                m_unk_1C = -2;
            }
        } else if (RecvEchoReply() >= 0) {
            m_unk_2C->Start();
            m_unk_24 = PING_PAUSE;
        }
        break;
    }
    case PING_PAUSE:
        if (m_unk_2C->IsExpired())
            m_unk_24 = PING_SEND;
        break;
    }
    usleep(1000);
    return false;
}

GLXPlayerPing::GLXPlayerPing(const char *host, int port)
{
    m_unk_14 = port;
    m_unk_1C = -1;
    m_unk_24 = PING_FINISHED;
    m_unk_C = XP_API_STRNEW(host);
    m_unk_10 = 0;
    m_ciPhoneSocket = GLXPlayerSocketFactory::GetSocket(m_unk_C, port, 0);
    m_unk_2C = new GLXPlayerPingTimer(TIMER_INTERVAL);
    m_unk_28 = new GLXPlayerPingTimer(TIMER_INTERVAL);
    m_unk_30 = 0x7b;
}

int GLXPlayerPing::SendEchoRequest()
{
    static unsigned short nId = m_unk_30;
    static unsigned short nSeq = 1;
    static EchoRequest echoReq;

    echoReq.m_type = ICMP_REQUEST;
    echoReq.m_code = 0;
    echoReq.m_checksum = 0;
    echoReq.m_id = nId;
    echoReq.m_sequence = nSeq++;
    for (int i = 0; i < ECHO_DATA_SIZE; ++i)
        echoReq.m_data[i] = i + ' ';
    echoReq.m_time = XP_API_GET_TIME();
    echoReq.m_checksum = InternetChecksum(reinterpret_cast<unsigned short *>(&echoReq), sizeof(echoReq));

    int sent = m_ciPhoneSocket->SendTo(reinterpret_cast<const char *>(&echoReq), sizeof(echoReq), m_unk_10, m_unk_14);
    if (sent < 0)
        m_unk_1C = -1;
    return sent;
}

int GLXPlayerPing::RecvEchoReply()
{
    EchoReply reply;
    XP_API_MEMSET(&reply, 0, sizeof(reply));
    int received = m_ciPhoneSocket->RecvFrom(reinterpret_cast<char *>(&reply), sizeof(reply));
    if (received < 0) {
        m_unk_1C = -1;
        return -1;
    }
    if (reply.m_echo.m_id != m_unk_30 || reply.m_echo.m_type != ICMP_REPLY) {
        XP_DEBUG_OUT("recv icmp packet from %s type=%d code=%d\n", inet_ntoa(reply.m_ip.m_source),
                     reply.m_echo.m_type, reply.m_echo.m_code);
        return -2;
    }
    m_unk_1C = XP_API_GET_TIME() - reply.m_echo.m_time;
    if (m_unk_1C > 0)
        XP_DEBUG_OUT("\nReply from: %s: bytes=%d seq:%d TTL=%d time=%dms\n", m_unk_10, ECHO_DATA_SIZE,
                     reply.m_echo.m_sequence, reply.m_ip.m_timeToLive, m_unk_1C);
    else
        XP_DEBUG_OUT("\nReply from: %s: bytes=%d seq:%d time<1ms\n", m_unk_10, ECHO_DATA_SIZE,
                     reply.m_echo.m_sequence);
    return received;
}

int GLXPlayerPing::WaitForEchoReply(int socket)
{
    fd_set readSet;
    memset(&readSet, 0, sizeof(readSet));
    readSet.fds_bits[static_cast<unsigned int>(socket) / 32] |= 1 << (socket % 32u);
    timeval timeout = {0, 0};
    return select(m_ciPhoneSocket->m_socket + 1, &readSet, 0, 0, &timeout);
}

GLXPlayerPing::~GLXPlayerPing()
{
    if (m_unk_C) {
        delete m_unk_C;
        m_unk_C = 0;
    }
    if (m_unk_10) {
        delete m_unk_10;
        m_unk_10 = 0;
    }
    if (m_unk_2C) {
        delete m_unk_2C;
        m_unk_2C = 0;
    }
    if (m_unk_28) {
        delete m_unk_28;
        m_unk_28 = 0;
    }
    if (m_ciPhoneSocket) {
        delete m_ciPhoneSocket;
        m_ciPhoneSocket = 0;
    }
}

bool GLXPlayerPing::Finish()
{
    m_unk_24 = PING_FINISHED;
    return false;
}
