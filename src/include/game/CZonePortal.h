#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/vector3d.h"

// size 0x84
struct CZonePortal {
    virtual ~CZonePortal(); // slot +0x00 0x111c5c

    CZonePortal(); // 0x110e34
    CZone *GetZone1() const { return m_unk_4C; }
    CZone *GetZone2() const { return m_unk_50; }
    CZone *GetOtherZone(const CZone *zone) const { return GetZone1() == zone ? GetZone2() : GetZone1(); }
    HEADER_INLINE bool NotOccluded(const CZonePortal *); // 0x110312
    int GetAmbianceCrossfadeDistance(); // 0x110ed8
    void SaveLoad(CMemoryStream *); // 0x110ee6
    void SaveSave(CMemoryStream *); // 0x110efe
    void Create(CMemoryStream *); // 0x110f18
    bool IntersectsWithFrustum(const glitch::scene::SViewFrustum &) const; // 0x110f5c
    bool PassedTroughPortal(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df *); // 0x1110bc
    void Draw(); // 0x1112a6
    bool IntersectsFrustum(glitch::scene::SViewFrustum &) const; // 0x111496
    void Init(); // 0x111d44
    HEADER_INLINE bool isOnSameSide(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x1122c6

    CTemplatePortal *m_templatePortal; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
    glitch::core::vector3df m_vertices[4]; // +0x10
    glitch::core::vector3df m_center; // +0x40
    CZone *m_unk_4C; // +0x4C
    CZone *m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    glitch::core::plane3df m_unk_5C; // +0x5C
    void AddOcclusion(const CZonePortal *portal) { m_unk_6C.insert(portal); }
    void RemoveOcclusion(const CZonePortal *portal) { m_unk_6C.erase(portal); }

    std::set<const CZonePortal *> m_unk_6C; // +0x6C
};
SIZE_IS(CZonePortal, 0x84);
AT(CZonePortal, m_templatePortal, 0x4);
AT(CZonePortal, m_center, 0x40);
AT(CZonePortal, m_unk_6C, 0x6C);
