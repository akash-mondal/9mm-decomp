#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"

// size 0x6C
struct CCinematicComponent : IComponent {
    virtual ~CCinematicComponent(); // slot +0x00 0x8826e
    virtual void OnEvent(int, const void *); // slot +0x08 0x87a5c
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x8983c
    virtual void Load(CMemoryStream *); // slot +0x10 0x8911c
    virtual void Init(); // slot +0x14 0x884fa
    virtual void ReInit(); // slot +0x18 0x88cca
    virtual void ResetComponent(); // slot +0x1C 0x876e4
    virtual void Update(int); // slot +0x20 0x88ff2
    virtual void Enable(bool, bool); // slot +0x3C 0x88e4e

    CCinematicComponent(CGameObject *); // 0x88604
    CContainerTrackAnimatedEvent *GetLeftTrackEvent(CContainerTracksAnimatedObject &, int); // 0x876ea
    void GetPosEventsForTime(CContainerTracksAnimatedPos &, int, int &, int &); // 0x87766
    void GetRotEventsForTime(CContainerTracksAnimatedRot &, int, int &, int &); // 0x877f6
    void GetScaleEventsForTime(CContainerTracksAnimatedScale &, int, int &, int &); // 0x87886
    void GetCamEventsForTime(CContainerTrackCinematicCamera &, int, int &, int &); // 0x87916
    static glitch::core::vector3df GetInterpolatedPosition(const glitch::core::vector3df &, const glitch::core::vector3df &, int, int, int); // 0x8799c
    void UpdateObjectScale(int, int); // 0x87a70
    void UpdateObjectPosition(int, int); // 0x87c4e
    void UpdateAnimations(int); // 0x87e74
    void UpdateCamera(int); // 0x87ff4
    void CreateAnimatedObjectsArray(); // 0x88348
    static glitch::core::quaternion GetInterpolatedRotation(const glitch::core::vector3df &, const glitch::core::vector3df &, int, int, int); // 0x88674
    void UpdateObjectRotation(int, int); // 0x888a2
    void UpdateObjects(int); // 0x88af0
    void UpdateScripts(int); // 0x88b4e
    void EndCinematic(); // 0x88d28

    CComponentCinematic *m_componentCinematic; // +0x10
    std::vector<TCinematicObject *> m_unk_14; // +0x14
    const glitch::scene::ISceneNode *m_sceneNode; // +0x20
    std::vector<TScriptEvent> m_unk_24; // +0x24
    int m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    bool m_unk_35; // +0x35
    CComponentListenerArray m_componentListenerArray; // +0x38
};
SIZE_IS(CCinematicComponent, 0x6C);
AT(CCinematicComponent, m_componentCinematic, 0x10);
AT(CCinematicComponent, m_unk_30, 0x30);
AT(CCinematicComponent, m_componentListenerArray, 0x38);
