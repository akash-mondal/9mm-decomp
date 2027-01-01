#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0xB8
struct GLXPlayerMessage : GLXPlayerWebComponent {
    virtual ~GLXPlayerMessage(); // slot +0x00 0x206b04
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x206956

    GLXPlayerMessage(); // 0x206b5c
    void processMsgCount(char *); // 0x205798
    void clearMessageList(); // 0x205974
    void processMySentMsgHeaderList(char *); // 0x205b8e
    void processMsgHeaderList(char *); // 0x20604a
    bool SendOnlineMessage(char *, int, char *, char *, int, bool); // 0x206634
    bool SendReadMessage(int messageId);
    bool SendReadMySentMessage(int messageId);
    bool SendDeleteMessage(int messageId);
    bool SendDelMySentMessage(int messageId);
    bool SendGetMySentMessageCount();
    bool SendGetMySentMessageHeader(int first, int count);
    char *getMsgDesUserNumber(int index, int field);
    char *getMsgDesUserName(int index, int field);
    void clearMsgCount();
    int getMsgType(int index);
    int getCurrentMsgPosition();
    int getCurrentMsgID();
    bool getMsgReadState(int index);
    char *getMsgCreatedTime(int index);
    char *getMsgDesUserNameList(int index);
    char *getMsgDesUserNumberList(int index);
    char *getMsgSender(int index);
    char *getMsgSenderNumber(int index);
    char *getMsgTitle(int index);
    int getMsgID(int index);
    int getMySentMsgCount();
    int getMsgCount(int type, int box);
    int getMsgListCount();

    int *m_unk_3C; // +0x3C
    char **m_unk_40; // +0x40
    char **m_unk_44; // +0x44
    char **m_unk_48; // +0x48
    char **m_unk_4C; // +0x4C
    char **m_unk_50; // +0x50
    char **m_unk_54; // +0x54
    bool *m_unk_58; // +0x58
    int *m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    char *m_unk_68; // +0x68
    int m_unk_6C[6][3]; // +0x6C
    int m_unk_B4; // +0xB4
};
SIZE_IS(GLXPlayerMessage, 0xB8);
AT(GLXPlayerMessage, m_glxPlayerHttp, 0x20);
AT(GLXPlayerMessage, m_unk_58, 0x58);
AT(GLXPlayerMessage, m_unk_B4, 0xB4);
