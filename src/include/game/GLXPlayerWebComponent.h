#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerComponent.h"

// size 0x3C
struct GLXPlayerWebComponent : GLXPlayerComponent {
    virtual ~GLXPlayerWebComponent(); // slot +0x00 0x205468
    virtual void Update(); // slot +0x08 0x2052e2
    virtual bool SendByGet(char *); // slot +0x0C 0x2051c0
    virtual bool SendByPost(char *); // slot +0x10 0x2050a0
    virtual void Cancel(); // slot +0x14 0x20516a
    virtual bool OnUpdateParse(); // slot +0x18 0x2055b0
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x204c36
    virtual bool OnUpdateFailure(int); // slot +0x20 0x20506c
    virtual int LoadConfig(); // slot +0x24 0x204c80

    GLXPlayerWebComponent(); // 0x20553c
    char *GetNextResponseToken(char *); // 0x204ed6
    bool IsNextResponseStringToken(const char *); // 0x204f2c
    int GetNextResponseIntToken(); // 0x204fd6

    char *m_unk_10; // +0x10
    char *m_unk_14; // +0x14
    char *m_unk_18; // +0x18
    char *m_unk_1C; // +0x1C
    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    char *m_unk_24; // +0x24
    int m_unk_28; // +0x28
    bool m_unk_2C; // +0x2C
    char pad_2D[7]; // +0x2D
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
SIZE_IS(GLXPlayerWebComponent, 0x3C);
AT(GLXPlayerWebComponent, m_unk_10, 0x10);
AT(GLXPlayerWebComponent, m_unk_1C, 0x1C);
AT(GLXPlayerWebComponent, m_glxPlayerHttp, 0x20);
AT(GLXPlayerWebComponent, m_unk_38, 0x38);
