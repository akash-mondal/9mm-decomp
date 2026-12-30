#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerSocket.h"

// size 0xCE0
struct CIPhoneSocket : GLXPlayerSocket {
    virtual ~CIPhoneSocket(); // slot +0x00 0x210492
    virtual int GetLocalIP(char *); // slot +0x08 0x21027a
    virtual int GetHostByName(char *); // slot +0x20 0x20fac2
    virtual bool GetHostName(char **); // slot +0x24 0x20fc0c
    virtual bool CreateSocket(); // slot +0x28 0x20fd46
    virtual int GetLastError(); // slot +0x2C 0x21026a
    virtual bool SetNonBlocking(); // slot +0x30 0x2101e2
    virtual bool Connect(); // slot +0x34 0x20fff4
    virtual bool ConnectByName(char *, unsigned short); // slot +0x38 0x2104ee
    virtual bool CloseSocket(); // slot +0x3C 0x20ffa6
    virtual int Select(GLXPlayerSocket::XSocketSelectFlag); // slot +0x40 0x20fee0
    virtual int Send(char *, int); // slot +0x44 0x20fdea
    virtual int Recv(char *, int); // slot +0x48 0x20fdb0
    virtual bool IsReadyForRW(); // slot +0x4C 0x20f82a
    virtual CIPhoneSocket *Accept(); // slot +0x50 0x210f18
    virtual int Bind(char *, unsigned short); // slot +0x54 0x210bfe
    virtual int SendTo(const char *, int, const char *, int); // slot +0x58 0x210b26
    virtual int RecvFrom(char *, int); // slot +0x5C 0x210a1c
    virtual int RecvFromUnkownIP(char *, int, char **, int *); // slot +0x60 0x210906
    virtual void Listen(int); // slot +0x64 0x20fb3e
    virtual int ConnectTo(char *, int); // slot +0x68 0x210d10
    virtual bool CreateTcpSocket(); // slot +0x6C 0x20fd02
    virtual bool CreateUdpSocket(); // slot +0x70 0x20fcbe
    virtual bool CreateIcmpSocket(); // slot +0x74 0x20fc7a
    virtual int GetSocketAddr(); // slot +0x78 0x20fb7e
    virtual int GetSocketPort(); // slot +0x7C 0x21088e
    virtual void SetBroadcast(); // slot +0x80 0x20fad2
    virtual int SendBroadcast(const char *, int, int); // slot +0x84 0x2107a6

    CIPhoneSocket(char *, int, GLXPlayerSocketObserver *); // 0x210ed2
    static void Startup(); // 0x21040e
};
SIZE_IS(CIPhoneSocket, 0xCE0);
