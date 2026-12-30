#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"

// size 0xA4
struct CCollisionComponent : IComponent {
    virtual ~CCollisionComponent(); // slot +0x00 0x92604
    virtual void OnEvent(int, const void *); // slot +0x08 0x92566
    virtual int GetType() const; // slot +0x0C 0x9255c
    virtual void Load(CMemoryStream *); // slot +0x10 0x931be
    virtual void Init(); // slot +0x14 0x9311a
    virtual void Update(int); // slot +0x20 0x93110
    HEADER_INLINE virtual bool CanBeParalyzed(); // slot +0x28 0x937b2
    virtual void RenderDebug(); // slot +0x34 0x92792

    CCollisionComponent(CGameObject *); // 0x92b8c
    bool IsCollisionEnabled() const; // 0x9251c
    unsigned char IsStatic(); // 0x92578
    void InitDinamicCollision(); // 0x92588
    void SelectColTris(const glitch::core::line3df &, std::vector<int> &, bool); // 0x928de
    void SelectColTris(const glitch::core::aabbox3df &, std::vector<int> &, bool); // 0x92a14
    void UpdateDinamicCollision(); // 0x92c6a

    glitch::core::aabbox3df m_unk_10; // +0x10
    CComponentCollision *m_componentCollision; // +0x28
    std::vector<glitch::core::triangle3df> m_unk_2C; // +0x2C
    std::vector<glitch::core::triangle3df> m_unk_38; // +0x38
    std::vector<SCollisionTriangleInfo> m_unk_44; // +0x44
    unsigned char m_unk_50; // +0x50
    CTriLooseOctTree *m_triLooseOctTree; // +0x54
    glitch::scene::ISceneNode *m_unk_58; // +0x58
    glitch::core::matrix4 m_unk_5C; // +0x5C
    int m_unk_A0; // +0xA0
};
SIZE_IS(CCollisionComponent, 0xA4);
AT(CCollisionComponent, m_unk_10, 0x10);
AT(CCollisionComponent, m_unk_44, 0x44);
AT(CCollisionComponent, m_unk_A0, 0xA0);
