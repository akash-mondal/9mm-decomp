#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x48
struct CHighwayComponent : IComponent {
    struct Segment;
    struct SegmentInfo;
    // size 0xC
    struct Segment {

        int m_unk_0; // +0x0
        float m_unk_4; // +0x4
        glitch::scene::ISceneNode *m_unk_8; // +0x8
    };
    // size 0x2C
    struct SegmentInfo {
        HEADER_INLINE SegmentInfo(); // 0x13a382
        HEADER_INLINE ~SegmentInfo() throw() HEADER_EMPTY_BODY // 0x13a44e
        HEADER_INLINE SegmentInfo(const CHighwayComponent::SegmentInfo &); // 0x13ab10
        HEADER_INLINE CHighwayComponent::SegmentInfo &operator=(const CHighwayComponent::SegmentInfo &); // 0x13b15a

        float m_unk_0; // +0x0
        std::vector<glitch::scene::ISceneNode *> m_unk_4; // +0x4
        std::vector<std::vector<glitch::scene::ISceneNode *> > m_unk_10; // +0x10
        std::vector<std::vector<int> > m_unk_1C; // +0x1C
        int m_unk_28; // +0x28
    };
    virtual ~CHighwayComponent(); // slot +0x00 0x1399d0
    virtual void Load(CMemoryStream *); // slot +0x10 0x139f5a
    virtual void OnEvent(int, const void *); // slot +0x08 0x1399ca
    virtual int GetType() const; // slot +0x0C 0x139994
    virtual void Init(); // slot +0x14 0x1399be
    virtual void ReInit(); // slot +0x18 0x1399c4
    virtual void ResetComponent(); // slot +0x1C 0x139958
    virtual void Update(int); // slot +0x20 0x139b92

    CHighwayComponent(CGameObject *); // 0x1398c8
    void WaitForSign(int); // 0x13999e

    CComponentHighway *m_componentHighway; // +0x10
    std::vector<CHighwayComponent::SegmentInfo> m_unk_14; // +0x14
    std::vector<CHighwayComponent::Segment> m_unk_20; // +0x20
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    float m_unk_44; // +0x44
};
SIZE_IS(CHighwayComponent, 0x48);
AT(CHighwayComponent, m_componentHighway, 0x10);
AT(CHighwayComponent, m_unk_34, 0x34);
AT(CHighwayComponent, m_unk_44, 0x44);
SIZE_IS(CHighwayComponent::Segment, 0xC);
AT(CHighwayComponent::Segment, m_unk_0, 0x0);
AT(CHighwayComponent::Segment, m_unk_8, 0x8);
SIZE_IS(CHighwayComponent::SegmentInfo, 0x2C);
AT(CHighwayComponent::SegmentInfo, m_unk_0, 0x0);
AT(CHighwayComponent::SegmentInfo, m_unk_10, 0x10);
AT(CHighwayComponent::SegmentInfo, m_unk_28, 0x28);
