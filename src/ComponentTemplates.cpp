// Gameplay/Core/ComponentTemplates.cpp
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"
#include "game/CComponentAIController.h"
#include "game/CComponentActorsCollision.h"
#include "game/CComponentAffectable.h"
#include "game/CComponentAnimated.h"
#include "game/CComponentAwareness.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CComponentBuiltinCollisionBox.h"
#include "game/CComponentBuiltinCollisionPlane.h"
#include "game/CComponentBuiltinColors.h"
#include "game/CComponentBuiltinCover.h"
#include "game/CComponentBuiltinCylinder.h"
#include "game/CComponentBuiltinEffect.h"
#include "game/CComponentBuiltinNavMesh.h"
#include "game/CComponentBuiltinNavMeshAuto.h"
#include "game/CComponentBuiltinPlane.h"
#include "game/CComponentBuiltinSkyBox.h"
#include "game/CComponentBuiltinTerrain.h"
#include "game/CComponentBuiltinWaypointBox.h"
#include "game/CComponentBullet.h"
#include "game/CComponentCinematic.h"
#include "game/CComponentCivilianAI.h"
#include "game/CComponentCollision.h"
#include "game/CComponentDebugDraw.h"
#include "game/CComponentDecal.h"
#include "game/CComponentDestroyable.h"
#include "game/CComponentDogFight.h"
#include "game/CComponentDoor.h"
#include "game/CComponentDoorAI.h"
#include "game/CComponentEnemyGroup.h"
#include "game/CComponentEnemySounds.h"
#include "game/CComponentEnemySpawnPoint.h"
#include "game/CComponentFireTrailAI.h"
#include "game/CComponentFollowWaypoint.h"
#include "game/CComponentFootStepSoundsComponent.h"
#include "game/CComponentGrenade.h"
#include "game/CComponentHealth.h"
#include "game/CComponentHighway.h"
#include "game/CComponentInteractive.h"
#include "game/CComponentItemsDroppable.h"
#include "game/CComponentJump.h"
#include "game/CComponentJumpZone.h"
#include "game/CComponentLensFlare.h"
#include "game/CComponentLevelPool.h"
#include "game/CComponentLevelProperties.h"
#include "game/CComponentLight.h"
#include "game/CComponentMeleeCombat.h"
#include "game/CComponentMesh.h"
#include "game/CComponentMetaZone.h"
#include "game/CComponentMotion.h"
#include "game/CComponentNPCAnimated.h"
#include "game/CComponentPickableItem.h"
#include "game/CComponentPlayerAnimation.h"
#include "game/CComponentPlayerBaseComponent.h"
#include "game/CComponentPlayerComponent.h"
#include "game/CComponentPlayerControl.h"
#include "game/CComponentPlayerObjective.h"
#include "game/CComponentPortalList.h"
#include "game/CComponentProjectile.h"
#include "game/CComponentRemotePlayerComponent.h"
#include "game/CComponentRollingBarrel.h"
#include "game/CComponentRunScript.h"
#include "game/CComponentScriptThread.h"
#include "game/CComponentSoldierAI.h"
#include "game/CComponentSoundPortal.h"
#include "game/CComponentSpawnManager.h"
#include "game/CComponentSpotTrigger.h"
#include "game/CComponentTargetable.h"
#include "game/CComponentThrowMotion.h"
#include "game/CComponentThrowable.h"
#include "game/CComponentTrigger.h"
#include "game/CComponentTutorial.h"
#include "game/CComponentWaypoint.h"
#include "game/CComponentWeapon.h"
#include "game/CComponentZonesLink.h"
#include "game/CComponentZonesOcclusion.h"

enum EComponentType {
    COMPONENT_BASE = 0,
    COMPONENT_MESH = 1,
    COMPONENT_ZONES_OCCLUSION = 3,
    COMPONENT_META_ZONE = 4,
    COMPONENT_TRIGGER = 5,
    COMPONENT_SPOT_TRIGGER = 6,
    COMPONENT_WAYPOINT = 7,
    COMPONENT_PLAYER_OBJECTIVE = 8,
    COMPONENT_MELEE_COMBAT = 9,
    COMPONENT_HIGHWAY = 10,
    COMPONENT_DOG_FIGHT = 11,
    COMPONENT_ANIMATED = 12,
    COMPONENT_NPC_ANIMATED = 13,
    COMPONENT_COLLISION = 14,
    COMPONENT_LIGHT = 15,
    COMPONENT_ACTORS_COLLISION = 16,
    COMPONENT_HEALTH = 17,
    COMPONENT_TARGETABLE = 18,
    COMPONENT_MOTION = 19,
    COMPONENT_RUN_SCRIPT = 20,
    COMPONENT_AWARENESS = 21,
    COMPONENT_AI_CONTROLLER = 22,
    COMPONENT_THROWABLE = 23,
    COMPONENT_JUMP = 24,
    COMPONENT_GRENADE = 25,
    COMPONENT_BULLET = 26,
    COMPONENT_ENEMY_GROUP = 27,
    COMPONENT_PROJECTILE = 28,
    COMPONENT_PLAYER_BASE_COMPONENT = 29,
    COMPONENT_WEAPON = 30,
    COMPONENT_DECAL = 31,
    COMPONENT_PLAYER_ANIMATION = 32,
    COMPONENT_PLAYER_COMPONENT = 33,
    COMPONENT_REMOTE_PLAYER_COMPONENT = 34,
    COMPONENT_PLAYER_CONTROL = 35,
    COMPONENT_DEBUG_DRAW = 36,
    COMPONENT_THROW_MOTION = 37,
    COMPONENT_FIRE_TRAIL_AI = 38,
    COMPONENT_TUTORIAL = 39,
    COMPONENT_LENS_FLARE = 40,
    COMPONENT_CINEMATIC = 41,
    COMPONENT_INTERACTIVE = 42,
    COMPONENT_DOOR = 43,
    COMPONENT_CIVILIAN_AI = 44,
    COMPONENT_SOLDIER_AI = 45,
    COMPONENT_ENEMY_SOUNDS = 46,
    COMPONENT_DESTROYABLE = 47,
    COMPONENT_SCRIPT_THREAD = 48,
    COMPONENT_SOUND_PORTAL = 49,
    COMPONENT_LEVEL_PROPERTIES = 50,
    COMPONENT_FOLLOW_WAYPOINT = 51,
    COMPONENT_FOOT_STEP_SOUNDS_COMPONENT = 52,
    COMPONENT_AFFECTABLE = 53,
    COMPONENT_PICKABLE_ITEM = 54,
    COMPONENT_ITEMS_DROPPABLE = 55,
    COMPONENT_LEVEL_POOL = 56,
    COMPONENT_DOOR_AI = 57,
    COMPONENT_SPAWN_MANAGER = 58,
    COMPONENT_ENEMY_SPAWN_POINT = 59,
    COMPONENT_JUMP_ZONE = 60,
    COMPONENT_ROLLING_BARREL = 61,
    COMPONENT_ZONES_LINK = 62,
    COMPONENT_PORTAL_LIST = 63,
    COMPONENT_BUILTIN_BOX = 64,
    COMPONENT_BUILTIN_PLANE = 65,
    COMPONENT_BUILTIN_CYLINDER = 66,
    COMPONENT_BUILTIN_SKY_BOX = 67,
    COMPONENT_BUILTIN_NAV_MESH = 68,
    COMPONENT_BUILTIN_NAV_MESH_AUTO = 69,
    COMPONENT_BUILTIN_TERRAIN = 70,
    COMPONENT_BUILTIN_EFFECT = 71,
    COMPONENT_BUILTIN_COLLISION_BOX = 72,
    COMPONENT_BUILTIN_COLLISION_PLANE = 73,
    COMPONENT_BUILTIN_COLORS = 74,
    COMPONENT_BUILTIN_WAYPOINT_BOX = 75,
    COMPONENT_BUILTIN_COVER = 76,
};

// The constructors stand in the headers of the original.
inline CComponentAnimated::CComponentAnimated()
{
}

inline CComponentBuiltinEffect::CComponentBuiltinEffect()
{
}

inline CComponentBuiltinTerrain::CComponentBuiltinTerrain()
    : m_unk_4(0)
    , m_unk_8(0)
    , m_unk_C(0)
    , m_unk_10(0)
{
}

inline CComponentBullet::CComponentBullet()
{
}

inline CComponentCinematic::CComponentCinematic()
{
}

inline CComponentCollision::CComponentCollision()
{
}

inline CComponentDestroyable::CComponentDestroyable()
{
}

inline CComponentDoor::CComponentDoor()
{
}

inline CComponentDoorAI::CComponentDoorAI()
{
}

inline CComponentEnemySpawnPoint::CComponentEnemySpawnPoint()
    : m_unk_14()
    , m_unk_24()
{
}

inline CComponentGrenade::CComponentGrenade()
{
}

inline CComponentHighway::CComponentHighway()
{
}

inline CComponentInteractive::CComponentInteractive()
{
}

inline CComponentLevelProperties::CComponentLevelProperties()
{
}

inline CComponentMesh::CComponentMesh()
{
}

inline CComponentPickableItem::CComponentPickableItem()
{
}

inline CComponentRollingBarrel::CComponentRollingBarrel()
{
}

inline CComponentSoldierAI::CComponentSoldierAI()
{
}

inline CComponentSoundPortal::CComponentSoundPortal()
{
}

inline CComponentSpawnManager::CComponentSpawnManager()
{
}

inline CComponentTrigger::CComponentTrigger()
{
}

inline CComponentWeapon::CComponentWeapon()
{
}

// Fills an existing template again from the library file.
IComponentBase *ReloadComponentTemplate(void *component, int type, CMemoryStream *stream)
{
    switch (type) {
    case COMPONENT_AI_CONTROLLER: {
        CComponentAIController *reloaded = static_cast<CComponentAIController *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ACTORS_COLLISION: {
        CComponentActorsCollision *reloaded = static_cast<CComponentActorsCollision *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_AFFECTABLE: {
        CComponentAffectable *reloaded = static_cast<CComponentAffectable *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ANIMATED: {
        CComponentAnimated *reloaded = static_cast<CComponentAnimated *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_AWARENESS: {
        CComponentAwareness *reloaded = static_cast<CComponentAwareness *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BASE: {
        CComponentBase *reloaded = static_cast<CComponentBase *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_BOX: {
        CComponentBuiltinBox *reloaded = static_cast<CComponentBuiltinBox *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_COLLISION_BOX: {
        CComponentBuiltinCollisionBox *reloaded = static_cast<CComponentBuiltinCollisionBox *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_COLLISION_PLANE: {
        CComponentBuiltinCollisionPlane *reloaded = static_cast<CComponentBuiltinCollisionPlane *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_COLORS:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_BUILTIN_COVER: {
        CComponentBuiltinCover *reloaded = static_cast<CComponentBuiltinCover *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_CYLINDER: {
        CComponentBuiltinCylinder *reloaded = static_cast<CComponentBuiltinCylinder *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_EFFECT: {
        CComponentBuiltinEffect *reloaded = static_cast<CComponentBuiltinEffect *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_NAV_MESH:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_BUILTIN_NAV_MESH_AUTO:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_BUILTIN_PLANE: {
        CComponentBuiltinPlane *reloaded = static_cast<CComponentBuiltinPlane *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_SKY_BOX: {
        CComponentBuiltinSkyBox *reloaded = static_cast<CComponentBuiltinSkyBox *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_TERRAIN: {
        CComponentBuiltinTerrain *reloaded = static_cast<CComponentBuiltinTerrain *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_BUILTIN_WAYPOINT_BOX:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_BULLET: {
        CComponentBullet *reloaded = static_cast<CComponentBullet *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_CINEMATIC: {
        CComponentCinematic *reloaded = static_cast<CComponentCinematic *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_CIVILIAN_AI: {
        CComponentCivilianAI *reloaded = static_cast<CComponentCivilianAI *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_COLLISION: {
        CComponentCollision *reloaded = static_cast<CComponentCollision *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DEBUG_DRAW: {
        CComponentDebugDraw *reloaded = static_cast<CComponentDebugDraw *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DECAL: {
        CComponentDecal *reloaded = static_cast<CComponentDecal *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DESTROYABLE: {
        CComponentDestroyable *reloaded = static_cast<CComponentDestroyable *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DOG_FIGHT: {
        CComponentDogFight *reloaded = static_cast<CComponentDogFight *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DOOR: {
        CComponentDoor *reloaded = static_cast<CComponentDoor *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_DOOR_AI: {
        CComponentDoorAI *reloaded = static_cast<CComponentDoorAI *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ENEMY_GROUP: {
        CComponentEnemyGroup *reloaded = static_cast<CComponentEnemyGroup *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ENEMY_SOUNDS: {
        CComponentEnemySounds *reloaded = static_cast<CComponentEnemySounds *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ENEMY_SPAWN_POINT: {
        CComponentEnemySpawnPoint *reloaded = static_cast<CComponentEnemySpawnPoint *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_FIRE_TRAIL_AI: {
        CComponentFireTrailAI *reloaded = static_cast<CComponentFireTrailAI *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_FOLLOW_WAYPOINT: {
        CComponentFollowWaypoint *reloaded = static_cast<CComponentFollowWaypoint *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_FOOT_STEP_SOUNDS_COMPONENT: {
        CComponentFootStepSoundsComponent *reloaded = static_cast<CComponentFootStepSoundsComponent *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_GRENADE: {
        CComponentGrenade *reloaded = static_cast<CComponentGrenade *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_HEALTH: {
        CComponentHealth *reloaded = static_cast<CComponentHealth *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_HIGHWAY: {
        CComponentHighway *reloaded = static_cast<CComponentHighway *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_INTERACTIVE: {
        CComponentInteractive *reloaded = static_cast<CComponentInteractive *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ITEMS_DROPPABLE: {
        CComponentItemsDroppable *reloaded = static_cast<CComponentItemsDroppable *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_JUMP: {
        CComponentJump *reloaded = static_cast<CComponentJump *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_JUMP_ZONE: {
        CComponentJumpZone *reloaded = static_cast<CComponentJumpZone *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_LENS_FLARE: {
        CComponentLensFlare *reloaded = static_cast<CComponentLensFlare *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_LEVEL_POOL: {
        CComponentLevelPool *reloaded = static_cast<CComponentLevelPool *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_LEVEL_PROPERTIES: {
        CComponentLevelProperties *reloaded = static_cast<CComponentLevelProperties *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_LIGHT: {
        CComponentLight *reloaded = static_cast<CComponentLight *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_MELEE_COMBAT: {
        CComponentMeleeCombat *reloaded = static_cast<CComponentMeleeCombat *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_MESH: {
        CComponentMesh *reloaded = static_cast<CComponentMesh *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_META_ZONE: {
        CComponentMetaZone *reloaded = static_cast<CComponentMetaZone *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_MOTION: {
        CComponentMotion *reloaded = static_cast<CComponentMotion *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_NPC_ANIMATED: {
        CComponentNPCAnimated *reloaded = static_cast<CComponentNPCAnimated *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PICKABLE_ITEM: {
        CComponentPickableItem *reloaded = static_cast<CComponentPickableItem *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PLAYER_ANIMATION: {
        CComponentPlayerAnimation *reloaded = static_cast<CComponentPlayerAnimation *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PLAYER_BASE_COMPONENT: {
        CComponentPlayerBaseComponent *reloaded = static_cast<CComponentPlayerBaseComponent *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PLAYER_COMPONENT: {
        CComponentPlayerComponent *reloaded = static_cast<CComponentPlayerComponent *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PLAYER_CONTROL: {
        CComponentPlayerControl *reloaded = static_cast<CComponentPlayerControl *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PLAYER_OBJECTIVE: {
        CComponentPlayerObjective *reloaded = static_cast<CComponentPlayerObjective *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_PORTAL_LIST:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_PROJECTILE: {
        CComponentProjectile *reloaded = static_cast<CComponentProjectile *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_REMOTE_PLAYER_COMPONENT: {
        CComponentRemotePlayerComponent *reloaded = static_cast<CComponentRemotePlayerComponent *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ROLLING_BARREL: {
        CComponentRollingBarrel *reloaded = static_cast<CComponentRollingBarrel *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_RUN_SCRIPT: {
        CComponentRunScript *reloaded = static_cast<CComponentRunScript *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_SCRIPT_THREAD:
        return static_cast<IComponentBase *>(component);
    case COMPONENT_SOLDIER_AI: {
        CComponentSoldierAI *reloaded = static_cast<CComponentSoldierAI *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_SOUND_PORTAL: {
        CComponentSoundPortal *reloaded = static_cast<CComponentSoundPortal *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_SPAWN_MANAGER: {
        CComponentSpawnManager *reloaded = static_cast<CComponentSpawnManager *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_SPOT_TRIGGER: {
        CComponentSpotTrigger *reloaded = static_cast<CComponentSpotTrigger *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_TARGETABLE: {
        CComponentTargetable *reloaded = static_cast<CComponentTargetable *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_THROW_MOTION: {
        CComponentThrowMotion *reloaded = static_cast<CComponentThrowMotion *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_THROWABLE: {
        CComponentThrowable *reloaded = static_cast<CComponentThrowable *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_TRIGGER: {
        CComponentTrigger *reloaded = static_cast<CComponentTrigger *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_TUTORIAL: {
        CComponentTutorial *reloaded = static_cast<CComponentTutorial *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_WAYPOINT: {
        CComponentWaypoint *reloaded = static_cast<CComponentWaypoint *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_WEAPON: {
        CComponentWeapon *reloaded = static_cast<CComponentWeapon *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ZONES_LINK: {
        CComponentZonesLink *reloaded = static_cast<CComponentZonesLink *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    case COMPONENT_ZONES_OCCLUSION: {
        CComponentZonesOcclusion *reloaded = static_cast<CComponentZonesOcclusion *>(component);
        reloaded->Load(stream);
        return reloaded;
    }
    default:
        return 0;
    }
}

IComponentBase *GenerateComponentTemplate(int type, CMemoryStream *stream)
{
    switch (type) {
    case COMPONENT_AI_CONTROLLER: {
        CComponentAIController *component = new CComponentAIController;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ACTORS_COLLISION: {
        CComponentActorsCollision *component = new CComponentActorsCollision;
        component->Load(stream);
        return component;
    }
    case COMPONENT_AFFECTABLE: {
        CComponentAffectable *component = new CComponentAffectable;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ANIMATED: {
        CComponentAnimated *component = new CComponentAnimated;
        component->Load(stream);
        return component;
    }
    case COMPONENT_AWARENESS: {
        CComponentAwareness *component = new CComponentAwareness;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BASE: {
        CComponentBase *component = new CComponentBase;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_BOX: {
        CComponentBuiltinBox *component = new CComponentBuiltinBox;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_COLLISION_BOX: {
        CComponentBuiltinCollisionBox *component = new CComponentBuiltinCollisionBox;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_COLLISION_PLANE: {
        CComponentBuiltinCollisionPlane *component = new CComponentBuiltinCollisionPlane;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_COLORS: {
        CComponentBuiltinColors *component = new CComponentBuiltinColors;
        return component;
    }
    case COMPONENT_BUILTIN_COVER: {
        CComponentBuiltinCover *component = new CComponentBuiltinCover;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_CYLINDER: {
        CComponentBuiltinCylinder *component = new CComponentBuiltinCylinder;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_EFFECT: {
        CComponentBuiltinEffect *component = new CComponentBuiltinEffect;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_NAV_MESH: {
        CComponentBuiltinNavMesh *component = new CComponentBuiltinNavMesh;
        return component;
    }
    case COMPONENT_BUILTIN_NAV_MESH_AUTO: {
        CComponentBuiltinNavMeshAuto *component = new CComponentBuiltinNavMeshAuto;
        return component;
    }
    case COMPONENT_BUILTIN_PLANE: {
        CComponentBuiltinPlane *component = new CComponentBuiltinPlane;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_SKY_BOX: {
        CComponentBuiltinSkyBox *component = new CComponentBuiltinSkyBox;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_TERRAIN: {
        CComponentBuiltinTerrain *component = new CComponentBuiltinTerrain;
        component->Load(stream);
        return component;
    }
    case COMPONENT_BUILTIN_WAYPOINT_BOX: {
        CComponentBuiltinWaypointBox *component = new CComponentBuiltinWaypointBox;
        return component;
    }
    case COMPONENT_BULLET: {
        CComponentBullet *component = new CComponentBullet;
        component->Load(stream);
        return component;
    }
    case COMPONENT_CINEMATIC: {
        CComponentCinematic *component = new CComponentCinematic;
        component->Load(stream);
        return component;
    }
    case COMPONENT_CIVILIAN_AI: {
        CComponentCivilianAI *component = new CComponentCivilianAI;
        component->Load(stream);
        return component;
    }
    case COMPONENT_COLLISION: {
        CComponentCollision *component = new CComponentCollision;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DEBUG_DRAW: {
        CComponentDebugDraw *component = new CComponentDebugDraw;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DECAL: {
        CComponentDecal *component = new CComponentDecal;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DESTROYABLE: {
        CComponentDestroyable *component = new CComponentDestroyable;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DOG_FIGHT: {
        CComponentDogFight *component = new CComponentDogFight;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DOOR: {
        CComponentDoor *component = new CComponentDoor;
        component->Load(stream);
        return component;
    }
    case COMPONENT_DOOR_AI: {
        CComponentDoorAI *component = new CComponentDoorAI;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ENEMY_GROUP: {
        CComponentEnemyGroup *component = new CComponentEnemyGroup;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ENEMY_SOUNDS: {
        CComponentEnemySounds *component = new CComponentEnemySounds;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ENEMY_SPAWN_POINT: {
        CComponentEnemySpawnPoint *component = new CComponentEnemySpawnPoint;
        component->Load(stream);
        return component;
    }
    case COMPONENT_FIRE_TRAIL_AI: {
        CComponentFireTrailAI *component = new CComponentFireTrailAI;
        component->Load(stream);
        return component;
    }
    case COMPONENT_FOLLOW_WAYPOINT: {
        CComponentFollowWaypoint *component = new CComponentFollowWaypoint;
        component->Load(stream);
        return component;
    }
    case COMPONENT_FOOT_STEP_SOUNDS_COMPONENT: {
        CComponentFootStepSoundsComponent *component = new CComponentFootStepSoundsComponent;
        component->Load(stream);
        return component;
    }
    case COMPONENT_GRENADE: {
        CComponentGrenade *component = new CComponentGrenade;
        component->Load(stream);
        return component;
    }
    case COMPONENT_HEALTH: {
        CComponentHealth *component = new CComponentHealth;
        component->Load(stream);
        return component;
    }
    case COMPONENT_HIGHWAY: {
        CComponentHighway *component = new CComponentHighway;
        component->Load(stream);
        return component;
    }
    case COMPONENT_INTERACTIVE: {
        CComponentInteractive *component = new CComponentInteractive;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ITEMS_DROPPABLE: {
        CComponentItemsDroppable *component = new CComponentItemsDroppable;
        component->Load(stream);
        return component;
    }
    case COMPONENT_JUMP: {
        CComponentJump *component = new CComponentJump;
        component->Load(stream);
        return component;
    }
    case COMPONENT_JUMP_ZONE: {
        CComponentJumpZone *component = new CComponentJumpZone;
        component->Load(stream);
        return component;
    }
    case COMPONENT_LENS_FLARE: {
        CComponentLensFlare *component = new CComponentLensFlare;
        component->Load(stream);
        return component;
    }
    case COMPONENT_LEVEL_POOL: {
        CComponentLevelPool *component = new CComponentLevelPool;
        component->Load(stream);
        return component;
    }
    case COMPONENT_LEVEL_PROPERTIES: {
        CComponentLevelProperties *component = new CComponentLevelProperties;
        component->Load(stream);
        return component;
    }
    case COMPONENT_LIGHT: {
        CComponentLight *component = new CComponentLight;
        component->Load(stream);
        return component;
    }
    case COMPONENT_MELEE_COMBAT: {
        CComponentMeleeCombat *component = new CComponentMeleeCombat;
        component->Load(stream);
        return component;
    }
    case COMPONENT_MESH: {
        CComponentMesh *component = new CComponentMesh;
        component->Load(stream);
        return component;
    }
    case COMPONENT_META_ZONE: {
        CComponentMetaZone *component = new CComponentMetaZone;
        component->Load(stream);
        return component;
    }
    case COMPONENT_MOTION: {
        CComponentMotion *component = new CComponentMotion;
        component->Load(stream);
        return component;
    }
    case COMPONENT_NPC_ANIMATED: {
        CComponentNPCAnimated *component = new CComponentNPCAnimated;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PICKABLE_ITEM: {
        CComponentPickableItem *component = new CComponentPickableItem;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PLAYER_ANIMATION: {
        CComponentPlayerAnimation *component = new CComponentPlayerAnimation;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PLAYER_BASE_COMPONENT: {
        CComponentPlayerBaseComponent *component = new CComponentPlayerBaseComponent;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PLAYER_COMPONENT: {
        CComponentPlayerComponent *component = new CComponentPlayerComponent;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PLAYER_CONTROL: {
        CComponentPlayerControl *component = new CComponentPlayerControl;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PLAYER_OBJECTIVE: {
        CComponentPlayerObjective *component = new CComponentPlayerObjective;
        component->Load(stream);
        return component;
    }
    case COMPONENT_PORTAL_LIST: {
        CComponentPortalList *component = new CComponentPortalList;
        return component;
    }
    case COMPONENT_PROJECTILE: {
        CComponentProjectile *component = new CComponentProjectile;
        component->Load(stream);
        return component;
    }
    case COMPONENT_REMOTE_PLAYER_COMPONENT: {
        CComponentRemotePlayerComponent *component = new CComponentRemotePlayerComponent;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ROLLING_BARREL: {
        CComponentRollingBarrel *component = new CComponentRollingBarrel;
        component->Load(stream);
        return component;
    }
    case COMPONENT_RUN_SCRIPT: {
        CComponentRunScript *component = new CComponentRunScript;
        component->Load(stream);
        return component;
    }
    case COMPONENT_SCRIPT_THREAD: {
        CComponentScriptThread *component = new CComponentScriptThread;
        return component;
    }
    case COMPONENT_SOLDIER_AI: {
        CComponentSoldierAI *component = new CComponentSoldierAI;
        component->Load(stream);
        return component;
    }
    case COMPONENT_SOUND_PORTAL: {
        CComponentSoundPortal *component = new CComponentSoundPortal;
        component->Load(stream);
        return component;
    }
    case COMPONENT_SPAWN_MANAGER: {
        CComponentSpawnManager *component = new CComponentSpawnManager;
        component->Load(stream);
        return component;
    }
    case COMPONENT_SPOT_TRIGGER: {
        CComponentSpotTrigger *component = new CComponentSpotTrigger;
        component->Load(stream);
        return component;
    }
    case COMPONENT_TARGETABLE: {
        CComponentTargetable *component = new CComponentTargetable;
        component->Load(stream);
        return component;
    }
    case COMPONENT_THROW_MOTION: {
        CComponentThrowMotion *component = new CComponentThrowMotion;
        component->Load(stream);
        return component;
    }
    case COMPONENT_THROWABLE: {
        CComponentThrowable *component = new CComponentThrowable;
        component->Load(stream);
        return component;
    }
    case COMPONENT_TRIGGER: {
        CComponentTrigger *component = new CComponentTrigger;
        component->Load(stream);
        return component;
    }
    case COMPONENT_TUTORIAL: {
        CComponentTutorial *component = new CComponentTutorial;
        component->Load(stream);
        return component;
    }
    case COMPONENT_WAYPOINT: {
        CComponentWaypoint *component = new CComponentWaypoint;
        component->Load(stream);
        return component;
    }
    case COMPONENT_WEAPON: {
        CComponentWeapon *component = new CComponentWeapon;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ZONES_LINK: {
        CComponentZonesLink *component = new CComponentZonesLink;
        component->Load(stream);
        return component;
    }
    case COMPONENT_ZONES_OCCLUSION: {
        CComponentZonesOcclusion *component = new CComponentZonesOcclusion;
        component->Load(stream);
        return component;
    }
    default:
        return 0;
    }
}

void CComponentSpawnManager::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerEnemySpawn());
        m_unk_4.back().m_unk_0 = stream->ReadInt();
    }

    count = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_10.push_back(CContainerWave());
        m_unk_10.back().Load(stream);
    }
}

void CComponentSoundPortal::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerSoundsFront());
        m_unk_4.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_10.push_back(CContainerSoundsBack());
        m_unk_10.back().Load(stream);
    }
}

void CComponentHighway::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerSegment());
        m_unk_4.back().Load(stream);
    }
    stream->ReadString(m_unk_10);
    m_unk_14 = stream->ReadFloat();
    m_unk_18.X = stream->ReadFloat();
    m_unk_18.Y = stream->ReadFloat();
    m_unk_18.Z = stream->ReadFloat();
}
