#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"

// size 0x3C
struct CDoorComponent : IComponent, IEventRecv {
    virtual ~CDoorComponent(); // slot +0x00 0x99d5c
    virtual void OnEvent(int, const void *); // slot +0x08 0x9913a
    virtual int GetType() const; // slot +0x0C 0x9912a
    virtual void Load(CMemoryStream *); // slot +0x10 0x992bc
    virtual void Init(); // slot +0x14 0x99a9a
    virtual void ReInit(); // slot +0x18 0x99134
    virtual void ResetComponent(); // slot +0x1C 0x99116
    virtual void Update(int); // slot +0x20 0x9990c
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x99210
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x991b2
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x3C 0x9927e

    CDoorComponent(CGameObject *); // 0x99c1a
    void SetLocked(bool); // 0x99140
    void SetEnabled(bool); // 0x9914e
    void SetAutoClosed(bool); // 0x99174
    bool IsOpened(); // 0x99182
    bool IsLocked(); // 0x9918e
    bool IsEnabled(); // 0x9919a
    bool IsAutoClosed(); // 0x991a6
    void SetOpened(bool, bool, bool, bool); // 0x99394
    void Interact(CGameObject *); // 0x996f0

    CComponentDoor *m_componentDoor; // +0x14
    int m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
    glitch::core::stringc m_unk_24; // +0x24
    glitch::core::stringc m_unk_28; // +0x28
    bool m_isOpened; // +0x2C
    bool m_isLocked; // +0x2D
    bool m_isEnabled; // +0x2E
    bool m_isAutoClosed; // +0x2F
    bool m_unk_30; // +0x30
    CCollisionComponent *m_unk_34; // +0x34
    CCollisionComponent *m_unk_38; // +0x38
};
SIZE_IS(CDoorComponent, 0x3C);
AT(CDoorComponent, m_componentDoor, 0x14);
AT(CDoorComponent, m_isOpened, 0x2C);
AT(CDoorComponent, m_unk_38, 0x38);
