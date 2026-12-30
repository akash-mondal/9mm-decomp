#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct GLXPlayerComponent {
    virtual ~GLXPlayerComponent(); // slot +0x00 0x202144
    virtual void Update() = 0; // slot +0x08

    GLXPlayerComponent(); // 0x20208e
    void RegisterObserver(GLXPlayerObserver *); // 0x2020bc
    void SetGGI(unsigned long); // 0x2020ca
    unsigned long GetGGI(); // 0x2020d8
    int GetUID(); // 0x2020e4
    void SetUID(char *); // 0x20219a

    GLXPlayerObserver *m_glxPlayerObserver; // +0x4
    unsigned long m_ggi; // +0x8
    char *m_uid; // +0xC
};
SIZE_IS(GLXPlayerComponent, 0x10); // estimated
AT(GLXPlayerComponent, m_glxPlayerObserver, 0x4);
AT(GLXPlayerComponent, m_uid, 0xC);
