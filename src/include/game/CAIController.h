#pragma once
#include "std.h"
#include "game/SourceRoot.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// __FILE__ of this header: the original files include it with two spellings, "AI/AIController.h" and "Ai/AiController.h".
#ifndef AI_CONTROLLER_FILE
#define AI_CONTROLLER_FILE SOURCE_ROOT "../../src/Gameplay/Core/AI/AIController.h"
#endif

// size 0x64
struct CAIController {
    virtual ~CAIController(); // slot +0x00 0x129ca2

    CAIController(void *); // 0x129d7e
    void RegisterLastPositionOfTarget(const glitch::core::vector3df &, CGameObject *, CZone *); // 0x129838
    void Update(int); // 0x129860
    CAIGroup *CreateGroup(int); // 0x12989e
    void AlertEnemies(CGameObject *); // 0x1298fe
    CAIGroup *GetGroupById(int); // 0x12995e
    void RegisterEnemy(CGameObject *); // 0x12998c
    void UnregisterEnemy(CGameObject *); // 0x129a4c
    void Reset(); // 0x129b74
    void ClearAll(); // 0x129bda

    static CAIController *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 39, AI_CONTROLLER_FILE);
        return Singleton;
    }

    static CAIController *Singleton; // 0x518c54

    std::map<void *, CGameObject *> m_unk_4; // +0x4
    std::map<void *, CGameObject *> m_unk_1C; // +0x1C
    glitch::core::vector3df m_unk_34; // +0x34
    CZone *m_zone; // +0x40
    CGameObject *m_gameObject; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    void *m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    std::vector<CAIGroup *> m_unk_58; // +0x58
};
SIZE_IS(CAIController, 0x64);
AT(CAIController, m_unk_4, 0x4);
AT(CAIController, m_unk_48, 0x48);
AT(CAIController, m_unk_58, 0x58);
