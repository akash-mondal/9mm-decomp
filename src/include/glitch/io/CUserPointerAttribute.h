#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x14
struct CUserPointerAttribute : glitch::io::IAttribute {
    virtual ~CUserPointerAttribute(); // slot +0x00 0x326b74
    virtual int getInt(); // slot +0x0C 0x321d92
    virtual bool getBool(); // slot +0x28 0x321d9e
    virtual void *getUserPointer(); // slot +0x84 0x321dca
    virtual void setString(const char *); // slot +0x90 0x322250
    virtual void setUserPointer(void *); // slot +0xF4 0x321dbc
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321db2
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321dd6
    virtual void getString(char *); // slot +0x10C 0x32222a

    CUserPointerAttribute(const char *, void *, bool); // 0x325404

    void *m_userPointer; // +0x10
};
}}
SIZE_IS(glitch::io::CUserPointerAttribute, 0x14);
AT(glitch::io::CUserPointerAttribute, m_userPointer, 0x10);
