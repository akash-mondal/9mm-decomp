#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x50
struct CNavMesh {
    ~CNavMesh(); // 0xfecfe
    CNavMesh(); // 0xffdba
    void SetVisible(bool); // 0xfec84
    void GetIndices(std::vector<unsigned short> &); // 0xfec8a
    void GetVertices(std::vector<glitch::core::vector3df> &); // 0xfecc6
    bool GetPathRestrictions(short, short, std::vector<glitch::core::line3df> &); // 0xfedd4
    void ConstructPath(const glitch::core::vector3df &, const glitch::core::vector3df &, const std::vector<glitch::core::line3df> &, unsigned int, unsigned int, std::vector<glitch::core::vector3df> &); // 0xfef96
    int GetCell(const glitch::core::vector3df &, glitch::core::vector3df &, bool); // 0xff444
    bool GetMovePath(const glitch::core::vector3df &, const glitch::core::vector3df &, std::vector<glitch::core::vector3df> &, bool); // 0xff8ee
    int GetClosestPointOnMesh(const glitch::core::vector3df &, glitch::core::vector3df &, short); // 0xffa2a
    glitch::core::vector3df GetClosestPointOnMesh(const glitch::core::vector3df &); // 0xffa54
    void Create(CMemoryStream *); // 0xffa90
    int GetNextMoveNeighbor(short, short); // 0x1002fc
    bool isOnSameSide(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &) const; // 0x10038e

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    glitch::core::vector3df m_unk_C; // +0xC
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    glitch::core::stringw *m_unk_30; // +0x30
    glitch::core::stringw *m_unk_34; // +0x34
    glitch::core::stringw *m_unk_38; // +0x38
    glitch::core::stringw *m_unk_3C; // +0x3C
    glitch::core::stringw *m_unk_40; // +0x40
    unsigned short m_unk_44; // +0x44
    glitch::core::stringw *m_unk_48; // +0x48
    char pad_4C[4]; // +0x4C
};
SIZE_IS(CNavMesh, 0x50);
AT(CNavMesh, m_unk_0, 0x0);
AT(CNavMesh, m_unk_28, 0x28);
AT(CNavMesh, m_unk_48, 0x48);
