#pragma once
#include "std.h"

// Supplies the request of a GLXPlayerSocket and takes its answer.
struct GLXPlayerSocketObserver {
    virtual char *GetRequestData() = 0; // slot +0x00
    virtual int GetRequestLength() = 0; // slot +0x04
    virtual void SetResponseData(char *, int) = 0; // slot +0x08
    virtual void SetResponseLen(int) = 0; // slot +0x0C
};
