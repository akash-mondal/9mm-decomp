#include "game/GLXPlayerPing.h"
#include "game/CIPhoneSocket.h"
#include "game/GLXPlayerSocketFactory.h"
#include <arpa/inet.h>
#include <sys/select.h>

extern "C" unsigned int XP_API_GET_TIME();
extern "C" char *XP_API_STRNEW(const char *source);
extern "C" void XP_API_MEMSET(void *memory, int value, unsigned int size);
extern "C" void XP_DEBUG_OUT(const char *format, ...);

struct PingTimer
{
    int m_startTime;
    int m_interval;
};

struct IpHeader
{
    unsigned char m_versionIhl;
    unsigned char m_typeOfService;
    unsigned short m_totalLength;
    unsigned short m_identification;
    unsigned short m_flagsAndOffset;
    unsigned char m_ttl;
    unsigned char m_protocol;
    unsigned short m_checksum;
    in_addr m_sourceAddress;
    in_addr m_destinationAddress;
};

struct IcmpEcho
{
    unsigned char m_type;
    unsigned char m_code;
    unsigned short m_checksum;
    unsigned short m_id;
    unsigned short m_sequence;
    unsigned short m_reserved[2];
    unsigned int m_timestamp;
};

struct EchoReplyPacket
{
    IpHeader m_ip;
    IcmpEcho m_icmp;
    unsigned char m_payload[0x144 - sizeof(IpHeader) - sizeof(IcmpEcho)];
};

struct EchoRequestFields
{
    unsigned char m_type;
    unsigned char m_code;
    unsigned short m_checksum;
    unsigned short m_id;
    unsigned short m_sequence;
    unsigned short m_reserved[2];
    unsigned int m_timestamp;
    unsigned char m_data[0x20];
};

union EchoRequestPacket
{
    EchoRequestFields m_fields;
    unsigned short m_words[sizeof(EchoRequestFields) / sizeof(unsigned short)];
};

extern unsigned short g_0051a738;
extern char g_0052c170[];
extern EchoRequestPacket g_0055bf00;

GLXPlayerPing::GLXPlayerPing(const char *host, int port)
{
    m_unk_8 = true;
    *reinterpret_cast<void **>(this) = g_0052c170 + 8;
    m_unk_14 = port;
    m_unk_1C = -1;
    m_unk_24 = 1;
    m_unk_C = XP_API_STRNEW(host);
    m_unk_10 = 0;
    m_ciPhoneSocket = GLXPlayerSocketFactory::GetSocket(m_unk_C, port, 0);

    PingTimer *cooldown = new PingTimer;
    cooldown->m_interval = 5000;
    cooldown->m_startTime = 0;
    m_unk_2C = reinterpret_cast<glitch::core::stringw *>(cooldown);

    PingTimer *timeout = new PingTimer;
    timeout->m_interval = 5000;
    timeout->m_startTime = 0;
    m_unk_28 = reinterpret_cast<glitch::core::stringw *>(timeout);

    m_unk_30 = 0x7b;
}

GLXPlayerPing::~GLXPlayerPing()
{
    if (m_unk_C)
    {
        delete m_unk_C;
        m_unk_C = 0;
    }

    if (m_unk_10)
    {
        delete m_unk_10;
        m_unk_10 = 0;
    }

    if (m_unk_2C)
    {
        delete reinterpret_cast<PingTimer *>(m_unk_2C);
        m_unk_2C = 0;
    }

    if (m_unk_28)
    {
        delete reinterpret_cast<PingTimer *>(m_unk_28);
        m_unk_28 = 0;
    }

    if (m_ciPhoneSocket)
    {
        delete m_ciPhoneSocket;
        m_ciPhoneSocket = 0;
    }
}

bool GLXPlayerPing::Finish()
{
    m_unk_24 = 1;
    return false;
}

int GLXPlayerPing::Prepare()
{
    if (!m_unk_C || m_unk_14 < 0 || !m_ciPhoneSocket->CreateIcmpSocket())
        return -1;

    m_unk_24 = 2;
    return 0;
}

int GLXPlayerPing::WaitForEchoReply(int socket)
{
    fd_set readSet;
    memset(&readSet, 0, sizeof(readSet));
    readSet.fds_bits[static_cast<unsigned int>(socket) >> 5] |= 1 << (socket & 0x1f);

    timeval timeout = {0, 0};
    return select(m_ciPhoneSocket->m_socket + 1, &readSet, 0, 0, &timeout);
}

int GLXPlayerPing::RecvEchoReply()
{
    EchoReplyPacket packet;
    XP_API_MEMSET(&packet, 0, sizeof(packet));

    int received = m_ciPhoneSocket->RecvFrom(reinterpret_cast<char *>(&packet), sizeof(packet));
    if (received < 0)
    {
        m_unk_1C = -1;
        return -1;
    }

    if (packet.m_icmp.m_id != m_unk_30 || packet.m_icmp.m_type != 0)
    {
        const char *sender = inet_ntoa(packet.m_ip.m_sourceAddress);
        XP_DEBUG_OUT("recv icmp packet from %s type=%d code=%d\n", sender,
                     packet.m_icmp.m_type, packet.m_icmp.m_code);
        return -2;
    }

    int elapsed = XP_API_GET_TIME() - packet.m_icmp.m_timestamp;
    m_unk_1C = elapsed;
    if (elapsed > 0)
    {
        XP_DEBUG_OUT("\nReply from: %s: bytes=%d seq:%d TTL=%d time=%dms\n",
                     m_unk_10, 0x20, packet.m_icmp.m_sequence,
                     packet.m_ip.m_ttl, elapsed);
    }
    else
    {
        XP_DEBUG_OUT("\nReply from: %s: bytes=%d seq:%d time<1ms\n",
                     m_unk_10, 0x20, packet.m_icmp.m_sequence);
    }

    return received;
}

int GLXPlayerPing::SendEchoRequest()
{
    static unsigned short nId = static_cast<unsigned short>(m_unk_30);
    unsigned short &nSeq = g_0051a738;
    EchoRequestPacket &echoReq = g_0055bf00;

    volatile EchoRequestFields &fields = echoReq.m_fields;
    fields.m_type = 8;
    fields.m_code = 0;
    fields.m_checksum = 0;
    echoReq.m_fields.m_id = nId;
    echoReq.m_fields.m_sequence = nSeq;
    ++nSeq;

    echoReq.m_fields.m_data[0] = 0x20;
    for (int i = 1; i < 0x20; ++i)
        echoReq.m_fields.m_data[i] = static_cast<unsigned char>(i + 0x20);

    echoReq.m_fields.m_timestamp = XP_API_GET_TIME();

    unsigned int sum = 0;
    for (int i = 0; i < 0x30; i += 2)
        sum += echoReq.m_words[i / 2];

    sum = (sum & 0xffff) + (sum >> 16);
    sum = (sum & 0xffff) + (sum >> 16);
    echoReq.m_fields.m_checksum = static_cast<unsigned short>(~sum);

    int sent = m_ciPhoneSocket->SendTo(reinterpret_cast<const char *>(&echoReq),
                                       sizeof(echoReq), m_unk_10, m_unk_14);
    if (sent < 0)
        m_unk_1C = -1;

    return sent;
}
