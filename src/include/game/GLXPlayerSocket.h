#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include <string>
#include <sys/select.h>

// size about 0xCE0 (never allocated alone)
struct GLXPlayerSocket {
    enum XSocketSelectFlag { XSOCKET_SELECT_FLAG_0 = 0, XSOCKET_SELECT_FLAG_1 = 1 };
    virtual ~GLXPlayerSocket(); // slot +0x00 0x20381c
    virtual int GetLocalIP(char *) = 0; // slot +0x08
    virtual void Start(); // slot +0x0C 0x2038a2
    virtual void Run(); // slot +0x10 0x2046d0
    virtual void Cancel(); // slot +0x14 0x2037ae
    virtual bool IsInProgress(); // slot +0x18 0x2037e4
    virtual bool IsErrorOccurred(); // slot +0x1C 0x20380a
    virtual int GetHostByName(char *) = 0; // slot +0x20
    virtual bool GetHostName(char **) = 0; // slot +0x24
    virtual bool CreateSocket() = 0; // slot +0x28
    virtual int GetLastError() = 0; // slot +0x2C
    virtual bool SetNonBlocking() = 0; // slot +0x30
    virtual bool Connect() = 0; // slot +0x34
    virtual bool ConnectByName(char *, unsigned short) = 0; // slot +0x38
    virtual bool CloseSocket() = 0; // slot +0x3C
    virtual int Select(GLXPlayerSocket::XSocketSelectFlag) = 0; // slot +0x40
    virtual int Send(char *, int) = 0; // slot +0x44
    virtual int Recv(char *, int) = 0; // slot +0x48
    virtual bool IsReadyForRW() = 0; // slot +0x4C
    virtual CIPhoneSocket *Accept() = 0; // slot +0x50
    virtual int Bind(char *, unsigned short) = 0; // slot +0x54
    virtual int SendTo(const char *, int, const char *, int) = 0; // slot +0x58
    virtual int RecvFrom(char *, int) = 0; // slot +0x5C
    virtual int RecvFromUnkownIP(char *, int, char **, int *) = 0; // slot +0x60
    virtual void Listen(int) = 0; // slot +0x64
    virtual int ConnectTo(char *, int) = 0; // slot +0x68
    virtual bool CreateTcpSocket() = 0; // slot +0x6C
    virtual bool CreateUdpSocket() = 0; // slot +0x70
    virtual bool CreateIcmpSocket() = 0; // slot +0x74
    virtual int GetSocketAddr() = 0; // slot +0x78
    virtual int GetSocketPort() = 0; // slot +0x7C
    virtual void SetBroadcast() = 0; // slot +0x80
    virtual int SendBroadcast(const char *, int, int) = 0; // slot +0x84

    GLXPlayerSocket(char *, int, GLXPlayerSocketObserver *); // 0x203914
    void SetAcceptPort(int); // 0x203760
    void SetSocket(int); // 0x203772
    void SetSocketType(int); // 0x203782
    unsigned int GetSendPercentage(); // 0x203794
    void SetAcceptIP(char *); // 0x2038f8
    int CalculateTotalLength(); // 0x203a80
    void RemoveHttpHeader(); // 0x203e06
    bool ParseChunkedContent(); // 0x203ec8
    int ParseHttpHeader(char *); // 0x204546

    unsigned int m_unk_4; // +0x4
    int m_socket; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    char *m_unk_14; // +0x14
    GLXPlayerSocketObserver *m_glxPlayerSocketObserver; // +0x18
    char pad_1C[2048]; // +0x1C
    int m_unk_81C; // +0x81C
    int m_socketType; // +0x820
    char *m_unk_824; // +0x824
    int m_acceptPort; // +0x828
    std::string m_unk_82C; // +0x82C
    bool m_unk_830; // +0x830
    bool m_unk_831; // +0x831
    bool m_unk_832; // +0x832
    int m_unk_834; // +0x834
    int m_unk_838; // +0x838
    unsigned int m_unk_83C; // +0x83C
    int m_unk_840; // +0x840
    int m_unk_844; // +0x844
    int m_unk_848; // +0x848
    int m_unk_84C; // +0x84C
    int m_unk_850; // +0x850
    int m_unk_854; // +0x854
    fd_set m_fdSet; // +0x858
    char pad_8D8[1032]; // +0x8D8
};
SIZE_IS(GLXPlayerSocket, 0xCE0); // estimated
AT(GLXPlayerSocket, m_unk_4, 0x4);
AT(GLXPlayerSocket, m_acceptPort, 0x828);
AT(GLXPlayerSocket, m_unk_854, 0x854);
