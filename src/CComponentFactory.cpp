#include "glitch/ps/PSConstants.h"
#include "game/CComponentFactory.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CAffectableComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CBoxNodeComponent.h"
#include "game/CBulletComponent.h"
#include "game/CCinematicComponent.h"
#include "game/CCivilianAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CCylinderNodeComponent.h"
#include "game/CDebugDrawComponent.h"
#include "game/CDecalComponent.h"
#include "game/CDestroyableComponent.h"
#include "game/CDogFightComponent.h"
#include "game/CDoorComponent.h"
#include "game/CEffectComponent.h"
#include "game/CEnemySoundsComponent.h"
#include "game/CEnemySpawnPointComponent.h"
#include "game/CFollowWaypointComponent.h"
#include "game/CFootstepSoundsComponent.h"
#include "game/CGroupComponent.h"
#include "game/CHealthComponent.h"
#include "game/CHighwayComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CItemsDroppableComponent.h"
#include "game/CJumpComponent.h"
#include "game/CJumpZoneComponent.h"
#include "game/CLensFlareComponent.h"
#include "game/CLightComponent.h"
#include "game/CMeleeCombatComponent.h"
#include "game/CMotionComponent.h"
#include "game/CPickableComponent.h"
#include "game/CPlaneNodeComponent.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CPlayerObjectiveComponent.h"
#include "game/CProjectileComponent.h"
#include "game/CRollingBarrelComponent.h"
#include "game/CRunScriptComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CSoundPortalComponent.h"
#include "game/CSpotTriggerComponent.h"
#include "game/CTargetableComponent.h"
#include "game/CTriggerComponent.h"
#include "game/CWeaponComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/RemotePlayerComponent.h"
#include <stdio.h>





// place unknown
IComponent *CComponentFactory::CreateComponent(int type, CGameObject *owner, void *component)
{
    IComponent *result;
    switch (type) {
    case 12:
        result = new CAnimationComponent(owner);
        break;
    case 13:
        result = new NPCAnimationComponent(owner);
        break;
    case 14:
        result = new CCollisionComponent(owner);
        break;
    case 15:
        result = new CLightComponent(owner);
        break;
    case 5:
        result = new CTriggerComponent(owner);
        break;
    case 60:
        result = new CJumpZoneComponent(owner);
        break;
    case 61:
        result = new CRollingBarrelComponent(owner);
        break;
    case 9:
        result = new CMeleeCombatComponent(owner);
        break;
    case 11:
        result = new CDogFightComponent(owner);
        break;
    case 19:
        result = new CMotionComponent(owner);
        break;
    case 17:
        result = new CHealthComponent(owner);
        break;
    case 18:
        result = new CTargetableComponent(owner);
        break;
    case 16:
        result = new CActorsCollisionComponent(owner);
        break;
    case 21:
        result = new CAwarenessComponent(owner);
        break;
    case 41:
        result = new CCinematicComponent(owner);
        break;
    case 10:
        result = new CHighwayComponent(owner);
        break;
    case 20:
        result = new CRunScriptComponent(owner);
        break;
    case 71:
        result = new CEffectComponent(owner);
        break;
    case 64:
        result = new CBoxNodeComponent(owner);
        break;
    case 65:
        result = new CPlaneNodeComponent(owner);
        break;
    case 66:
        result = new CCylinderNodeComponent(owner);
        break;
    case 26:
        result = new CBulletComponent(owner);
        break;
    case 24:
        result = new CJumpComponent(owner);
        break;
    case 28:
        result = new CProjectileComponent(owner);
        break;
    case 29:
        result = new CPlayerBaseComponent(owner);
        break;
    case 32:
        result = new PlayerAnimationComponent(owner);
        break;
    case 33:
        result = new PlayerComponent(owner);
        break;
    case 34:
        result = new RemotePlayerComponent(owner);
        break;
    case 27:
        result = new CGroupComponent(owner);
        break;
    case 36:
        result = new CDebugDrawComponent(owner);
        break;
    case 40:
        result = new CLensFlareComponent(owner);
        break;
    case 42:
        result = new CInteractiveComponent(owner);
        break;
    case 43:
        result = new CDoorComponent(owner);
        break;
    case 45:
        result = new CSoldierAIComponent(owner);
        break;
    case 44:
        result = new CCivilianAIComponent(owner);
        break;
    case 51:
        result = new CFollowWaypointComponent(owner);
        break;
    case 52:
        result = new CFootstepSoundsComponent(owner);
        break;
    case 54:
        result = new CPickableComponent(owner);
        break;
    case 55:
        result = new CItemsDroppableComponent(owner);
        break;
    case 47:
        result = new CDestroyableComponent(owner);
        break;
    case 6:
        result = new CSpotTriggerComponent(owner);
        break;
    case 30:
        result = new CWeaponComponent(owner);
        break;
    case 53:
        result = new CAffectableComponent(owner);
        break;
    case 59:
        result = new CEnemySpawnPointComponent(owner);
        break;
    case 8:
        result = new CPlayerObjectiveComponent(owner);
        break;
    case 49:
        result = new CSoundPortalComponent(owner);
        break;
    case 31:
        result = new CDecalComponent(owner);
        break;
    case 46:
        result = new CEnemySoundsComponent(owner);
        break;
    case 7:
    case 22:
    case 35:
    case 63:
        return NULL;
    default:
        printf("assert %s failed(%d) %s\n", "0 && \" Unknown COMPONENT !!!\\n\"", 402, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/ComponentFactory.cpp");
        return NULL;
    }
    if (result)
        result->m_unk_8 = component;
    return result;
}
