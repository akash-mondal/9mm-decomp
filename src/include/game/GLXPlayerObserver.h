#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone)
struct GLXPlayerObserver {
    virtual void OnNetworkError() = 0; // slot +0x00
    virtual void OnRequestTimeout(int) = 0; // slot +0x04
    virtual void OnRequestSuccess(int, char *, int) = 0; // slot +0x08
    virtual void OnRequestFailure(int, int) = 0; // slot +0x0C
    virtual void OnDownloadError(int); // slot +0x10 0x134f1a
    virtual ~GLXPlayerObserver() {} // slot +0x14

    GLXPlayerWebComponent *m_unk_4; // +0x4
    GLXPlayerWebComponent *m_unk_8; // +0x8
};
SIZE_IS(GLXPlayerObserver, 0xC); // estimated
AT(GLXPlayerObserver, m_unk_4, 0x4);
AT(GLXPlayerObserver, m_unk_8, 0x8);
