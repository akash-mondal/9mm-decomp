#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x1C
struct CMemoryStream {
    CMemoryStream(int); // 0x1a9166
    ~CMemoryStream(); // 0x1a96e4
    CMemoryStream(const void *, unsigned int, bool); // 0x1a97c2
    HEADER_INLINE char *GetData(int); // 0x60ce
    void Read(float &); // 0x1a8c0a
    float ReadFloat(); // 0x1a8c94
    void Read(glitch::core::vector3df &); // 0x1a8d2e
    void Read(int &); // 0x1a8d68
    int ReadInt(); // 0x1a8df2
    void Read(unsigned short &); // 0x1a8e8e
    void Read(short &); // 0x1a8ef8
    int ReadBlockStart(); // 0x1a8f62
    int ReadShort(); // 0x1a8f80
    void Read(unsigned char &); // 0x1a8fe2
    char ReadChar(); // 0x1a9030
    bool ReadBool(); // 0x1a907c
    void ReadData(void *, int); // 0x1a90cc
    const char *ReadString(); // 0x1a9130
    bool AssureAddSize(int); // 0x1a91d0
    void WriteData(const void *, int); // 0x1a9260
    void WriteString(const char *); // 0x1a92b2
    void Write(float); // 0x1a9314
    void WriteFloat(float); // 0x1a9372
    void Write(const glitch::core::vector3df &); // 0x1a93d0
    void Write(int); // 0x1a9414
    void WriteInt(int); // 0x1a947c
    void Write(unsigned short); // 0x1a94e4
    void Write(short); // 0x1a9538
    void WriteBlockStart(); // 0x1a958c
    void WriteShort(short); // 0x1a95be
    void Write(unsigned char); // 0x1a9612
    void WriteChar(char); // 0x1a9658
    void WriteBool(bool); // 0x1a969e
    void Write(const std::vector<int> &); // 0x1a971e
    void Read(std::vector<int> &); // 0x1a976c
    void ReadString(glitch::core::stringc &); // 0x1a9800
    void ReadBlockEnd(); // 0x1a988c
    void SkipBlock(); // 0x1a98fe
    void Read(bool &); // 0x1a9958
    void WriteBlockEnd(); // 0x1a99aa
    void Write(bool); // 0x1a9a6e

    FORCE_INLINE void Skip(int length)
    {
        m_unk_C += length;
        if (m_unk_C > m_unk_8)
            printf("assert %s failed(%d) %s\n", "m_pos <= m_length", 26, "../../src/IO/Memory/MemoryStream.h");
    }

    char *m_unk_0; // +0x0
    unsigned int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    std::vector<int> m_unk_10; // +0x10
};
SIZE_IS(CMemoryStream, 0x1C);
AT(CMemoryStream, m_unk_0, 0x0);
AT(CMemoryStream, m_unk_8, 0x8);
AT(CMemoryStream, m_unk_10, 0x10);
