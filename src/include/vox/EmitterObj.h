#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handlable.h"
#include "vox/Mutex.h"
#include "vox/VoxVector3f.h"

namespace vox {
// size 0x18C
struct EmitterObj : vox::Handlable {
    virtual ~EmitterObj(); // slot +0x00 0x1d2eb6

    EmitterObj(long long, int, int, int, vox::DriverSourceInterface *, vox::DecoderCursorInterface *, vox::DataObj *); // 0x1d2eec
    void ProcessNonNativeData(float); // 0x1ce9f6
    void Update3D(); // 0x1ceadc
    void UpdateDSP(float); // 0x1ced98
    void CleanUp(); // 0x1cee1c
    void SetPlayCursor(float); // 0x1cee90
    float GetPlayCursor(); // 0x1cefca
    bool IsPlaying(); // 0x1cf034
    void Reset(); // 0x1cf084
    void SetLoop(bool); // 0x1cf0b4
    float GetPitch(); // 0x1cf0ee
    bool IsGroup(unsigned int); // 0x1cf128
    void SetGroup(int); // 0x1cf168
    int GetGroup(); // 0x1cf19e
    bool ShouldDie(); // 0x1cf1ce
    void Get3DParameterfv(int, vox::VoxVector3f &); // 0x1cf526
    void Get3DParameter3f(int, float &, float &, float &); // 0x1cf5e8
    void Get3DParameterf(int, float &); // 0x1cf6be
    void Set3DParameterfv(int, const vox::VoxVector3f &); // 0x1cf76c
    void Set3DParameter3f(int, float, float, float); // 0x1cf84e
    void Set3DParameterf(int, float); // 0x1cf956
    void Set3DParameteri(int, int); // 0x1cfa3a
    void SetDefaultParameters(); // 0x1cfac0
    void SetDSPParameter(int, void *); // 0x1cfea2
    void SetPitch(float, float); // 0x1cff3c
    void SetGain(float, float); // 0x1d0006
    void Resume(float); // 0x1d00b4
    void Pause(float); // 0x1d019c
    void Stop(float); // 0x1d036e
    void Play(float); // 0x1d053c
    void ProcessNativeData(float); // 0x1d077a
    bool LoadAsync(); // 0x1d26e2
    void Update(float); // 0x1d2a2c

    vox::Mutex m_mutex; // +0x14
    bool m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    bool m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    bool m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    bool m_unk_90; // +0x90
    float m_unk_94; // +0x94
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    float m_unk_A0; // +0xA0
    float m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    bool m_unk_AC; // +0xAC
    char pad_AD[3]; // +0xAD
    bool m_unk_B0; // +0xB0
    bool m_unk_B1; // +0xB1
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    bool m_unk_BC; // +0xBC
    bool m_unk_BD; // +0xBD
    vox::VoxVector3f m_unk_C0; // +0xC0
    vox::VoxVector3f m_unk_CC; // +0xCC
    vox::VoxVector3f m_unk_D8; // +0xD8
    int m_unk_E4; // +0xE4
    float m_unk_E8; // +0xE8
    float m_unk_EC; // +0xEC
    float m_unk_F0; // +0xF0
    float m_unk_F4; // +0xF4
    float m_unk_F8; // +0xF8
    float m_unk_FC; // +0xFC
    float m_unk_100; // +0x100
    bool m_unk_104; // +0x104
    bool m_unk_105; // +0x105
    bool m_unk_106; // +0x106
    bool m_unk_107; // +0x107
    bool m_unk_108; // +0x108
    bool m_unk_109; // +0x109
    bool m_unk_10A; // +0x10A
    bool m_unk_10B; // +0x10B
    bool m_unk_10C; // +0x10C
    bool m_unk_10D; // +0x10D
    bool m_unk_10E; // +0x10E
    glitch::core::stringw *m_unk_110; // +0x110
    glitch::core::stringw *m_unk_114; // +0x114
    std::vector<unsigned char *, vox::SAllocator<unsigned char *> > m_unk_118; // +0x118
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    unsigned long m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    vox::DriverSourceInterface *m_driverSourceInterface; // +0x134
    vox::DecoderCursorInterface *m_decoderCursorInterface; // +0x138
    vox::DataObj *m_dataObj; // +0x13C
    bool m_unk_140; // +0x140
    bool m_unk_141; // +0x141
    int m_unk_144; // +0x144
    float m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
    int m_unk_150; // +0x150
    bool m_unk_154; // +0x154
    int m_unk_158; // +0x158
    int m_unk_15C; // +0x15C
    int m_unk_160; // +0x160
    int m_unk_164; // +0x164
    bool m_unk_168; // +0x168
    bool m_unk_169; // +0x169
    bool m_unk_16A; // +0x16A
    char pad_16B[33]; // +0x16B
};
}
SIZE_IS(vox::EmitterObj, 0x18C);
AT(vox::EmitterObj, m_mutex, 0x14);
AT(vox::EmitterObj, m_unk_EC, 0xEC);
AT(vox::EmitterObj, m_unk_16A, 0x16A);
