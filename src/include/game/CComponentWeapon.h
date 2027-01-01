#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerSounds_.h"
#include "game/IComponentBase.h"

struct CContainerSoundsVector : std::vector<CContainerSounds_> {
    void clear()
    {
        CContainerSounds_ *start = this->_M_impl._M_start;
        CContainerSounds_ *it = start;
        CContainerSounds_ *end = this->_M_impl._M_finish;
        while (end != it) {
            this->_M_get_Tp_allocator().destroy(it);
            ++it;
        }
        this->_M_impl._M_finish = start;
    }
};

// size 0x98
struct CComponentWeapon : IComponentBase {
    HEADER_INLINE virtual ~CComponentWeapon() HEADER_EMPTY_BODY // slot +0x00 0x662ba

    HEADER_INLINE CComponentWeapon(); // 0x6547e
    HEADER_INLINE void Load(CMemoryStream *); // 0x65f7a

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    float m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    glitch::core::stringc m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    glitch::core::stringc m_unk_78; // +0x78
    glitch::core::stringc m_unk_7C; // +0x7C
    CContainerSoundsVector m_unk_80; // +0x80
    glitch::core::stringc m_unk_8C; // +0x8C
    glitch::core::stringc m_unk_90; // +0x90
    glitch::core::stringc m_unk_94; // +0x94
};
SIZE_IS(CComponentWeapon, 0x98);
AT(CComponentWeapon, m_unk_4, 0x4);
AT(CComponentWeapon, m_unk_48, 0x48);
AT(CComponentWeapon, m_unk_94, 0x94);

inline CComponentWeapon::CComponentWeapon()
{
}
