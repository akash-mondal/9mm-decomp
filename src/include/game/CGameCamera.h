#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CGameObject.h"
#include "game/SmoothValue.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"

// size 0x3E4
struct CGameCamera : CGameObject {
    struct ShakeEffect;
    // size 0xC
    struct ShakeEffect {

        float m_unk_0; // +0x0
        float m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    virtual ~CGameCamera(); // slot +0x00 0xf9ac4
    virtual void Update(int); // slot +0x10 0xfa930
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x40 0xf985e
    virtual void SwitchAnim(); // slot +0x44 0xf93d4
    virtual void SetRotation(const glitch::core::quaternion &); // slot +0x48 0xf93fc

    CGameCamera(); // 0xfa42a
    void InitCamera(glitch::collada::CCameraSceneNode *); // 0xf9322
    void SetDrawDistance(); // 0xf939a
    int GetCameraState(); // 0xf93c0
    void SetDirectionToReach(const glitch::core::vector3df &, const glitch::core::vector3df &, float, bool); // 0xf93ce
    bool IsActiveCamera(); // 0xf93da
    void SetFovInterpolation(float, float); // 0xf9402
    void UpdateFOV(int); // 0xf9454
    void ResetInterpolation(); // 0xf9530
    void ResetCamera(); // 0xf9540
    void PlayCameraAnimation(int, bool); // 0xf9696
    void StartShakeEffect(int, float, float); // 0xf96e2
    void Init(); // 0xf9714
    void setTarget(CGameObject *, float, float, const glitch::core::vector3df &); // 0xf9798
    void ActivateFromCurrentCamera(); // 0xf9986
    void UpdateListenerPosition(bool); // 0xf9bd4
    void SetState(int); // 0xf9d80
    void SwitchToPlayerCamera(); // 0xf9f48
    void StartDogFightCamera(CGameObject *, CGameObject *); // 0xf9f6e
    void StartMeleeCombatCamera(CGameObject *, CGameObject *); // 0xfa03a
    void StartDeathCamera(CGameObject *); // 0xfa106
    void StartKillCamera(CGameObject *, bool); // 0xfa2cc
    void LookTo(const glitch::core::vector3df &, int); // 0xfa734

    static unsigned char DEFAULT_FOV[1424]; // 0x477310
    static CGameObject *s_animObject; // 0x518c30
    static int FOV; // 0x518c24
    static float ZFAR; // 0x518c2c
    static float ZNEAR; // 0x518c28

    glitch::scene::ISceneNode *m_unk_20C; // +0x20C
    CGameObject *m_unk_210; // +0x210
    float m_unk_214; // +0x214
    float m_unk_218; // +0x218
    float m_unk_21C; // +0x21C
    float m_unk_220; // +0x220
    glitch::core::quaternion m_unk_224; // +0x224
    glitch::core::quaternion m_unk_234; // +0x234
    int m_unk_244; // +0x244
    int m_unk_248; // +0x248
    bool m_unk_24C; // +0x24C
    int m_unk_250; // +0x250
    int m_unk_254; // +0x254
    int m_unk_258; // +0x258
    float m_unk_25C; // +0x25C
    float m_unk_260; // +0x260
    float m_unk_264; // +0x264
    int m_unk_268; // +0x268
    std::deque<glitch::core::vector3df> m_unk_26C; // +0x26C
    std::vector<CGameCamera::ShakeEffect> m_unk_294; // +0x294
    int m_unk_2A0; // +0x2A0
    int m_unk_2A4; // +0x2A4
    int m_unk_2A8; // +0x2A8
    glitch::core::vector3df m_unk_2AC; // +0x2AC
    SmoothValue<glitch::core::vector3df> m_unk_2B8; // +0x2B8
    SmoothValue<float> m_unk_2EC; // +0x2EC
    SmoothValue<glitch::core::vector3df> m_unk_318; // +0x318
    SmoothValue<float> m_unk_34C; // +0x34C
    glitch::core::vector3df m_unk_378; // +0x378
    glitch::scene::ISceneNode *m_unk_384; // +0x384
    glitch::scene::ISceneNode *m_unk_388; // +0x388
    glitch::scene::ISceneNode *m_unk_38C; // +0x38C
    float m_unk_390; // +0x390
    float m_unk_394; // +0x394
    int m_cameraState; // +0x398
    bool m_unk_39C; // +0x39C
    bool m_unk_39D; // +0x39D
    CGameObject *m_unk_3A0; // +0x3A0
    glitch::scene::ISceneNode *m_unk_3A4; // +0x3A4
    float m_unk_3A8; // +0x3A8
    float m_unk_3AC; // +0x3AC
    float m_unk_3B0; // +0x3B0
    float m_unk_3B4; // +0x3B4
    bool m_unk_3B8; // +0x3B8
    CGameObject *m_unk_3BC; // +0x3BC
    glitch::scene::ISceneNode *m_unk_3C0; // +0x3C0
    std::map<long, int> m_unk_3C4; // +0x3C4
    float m_unk_3DC; // +0x3DC
    bool m_unk_3E0; // +0x3E0
};
SIZE_IS(CGameCamera, 0x3E4);
AT(CGameCamera, m_unk_20C, 0x20C);
AT(CGameCamera, m_unk_2B8, 0x2B8);
AT(CGameCamera, m_unk_3E0, 0x3E0);
SIZE_IS(CGameCamera::ShakeEffect, 0xC);
AT(CGameCamera::ShakeEffect, m_unk_0, 0x0);
AT(CGameCamera::ShakeEffect, m_unk_8, 0x8);
