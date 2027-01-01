#include "glitch/ps/PSConstants.h"

#include "game/CBulletComponent.h"

#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CBulletSceneNode.h"
#include "game/CBulletTime.h"
#include "game/CComponentBullet.h"
#include "game/CContainerSurface.h"
#include "game/CDamage.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/EvBulletTravel.h"
#include "game/GlobalEventManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/RemotePlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/IDevice.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"

#include <cmath>
#include <cstdio>
#include <string>

extern glitch::IDevice *g_device;
extern C9mmSceneManager *g_sceneManager;

int random(int, int);

enum
{
    COMPONENT_BULLET = 26,
    COMPONENT_SOLDIER_AI = 45,
    COMPONENT_EFFECT = 71,

    EVENT_OBJECT_REMOVED = 0x25,

    WEAPON_KNIFE = 9075,
    WEAPON_GRENADE = 9088,
    WEAPON_INSTANT = 9120,
    WEAPON_TRACER = 9121,

    ELEMENT_IMPACT_GROUND = 9033,
    ELEMENT_IMPACT_FABRIC = 9035,
    ELEMENT_IMPACT_CERAMIC = 9036,
    ELEMENT_IMPACT_WOOD = 9037,
    ELEMENT_IMPACT_METAL = 9038,
    ELEMENT_TRACER = 9189,

    MATERIAL_NONE = 0,
    MATERIAL_COUNT = 20,
    MATERIAL_UNKNOWN = 19,

    MOOD_4 = 4,
    MOOD_9 = 9,

    DAMAGE_SPLASH = 13,
    INSTANT_SPEED = 100000,
    MULTIPLAYER_EXTRA_SPEED = 3500,
    MAX_PLAYERS = 12,

    ANIMATION_FLAGS = 0x80
};

struct SMaterialEvent
{
    unsigned int material;
    std::string event;
};

static const SMaterialEvent MATERIAL_IMPACT_EVENTS[MATERIAL_COUNT] = {
    {0, "env_bi_generic"},
    {1, "env_bi_gravel"},
    {2, "env_bi_gravel"},
    {3, "env_imp_obj_couch"},
    {4, "env_bi_ceramic"},
    {5, "env_bi_ceramic"},
    {6, "env_bi_wood"},
    {7, "env_bi_wood"},
    {8, "env_bi_metal"},
    {9, "env_bi_gravel"},
    {10, ""},
    {11, "env_bi_plastic"},
    {12, "env_bi_gravel"},
    {13, "env_bi_gravel"},
    {14, "env_bi_wood"},
    {15, "env_bi_gravel"},
    {16, "env_bi_gravel"},
    {17, "env_bi_extinguisher"},
    {18, "env_bi_generic"},
    {19, "env_bi_generic"},
};

struct EvObjectRemoved : IEvent
{
    CGameObject *m_object;
};

static inline const std::string &GetImpactEvent(unsigned int material)
{
    for (int i = 0; i < MATERIAL_COUNT; ++i) {
        if (MATERIAL_IMPACT_EVENTS[i].material == material)
            return MATERIAL_IMPACT_EVENTS[i].event;
    }
    return MATERIAL_IMPACT_EVENTS[0].event;
}

static inline void PlayEventAt(const char *event, glitch::core::vector3df position, int channel = 0)
{
    VoxSoundManager::GetInstance()->PlayEvent(event, position, channel);
}

namespace glitch { namespace core {

template<typename T, typename U> inline __typeof__(T() + U()) hPlus(T a, U b) { return a + b; }

inline void quaternion::getMatrix(matrix4 &dest) const
{
    const float x2 = hPlus(X, X);
    const float xx = X * x2;
    const float y2 = Y + Y;
    const float z2 = Z + Z;
    const float zz = Z * z2;
    const float xy = x2 * Y;
    const float xz = x2 * Z;
    const float wx = x2 * W;
    const float yz = y2 * Z;
    const float wy = y2 * W;
    const float wz = z2 * W;
    const float yy = Y * y2;

    dest[0] = 1.0f - yy - zz;
    dest[1] = xy + wz;
    dest[2] = xz - wy;
    dest[3] = 0.0f;

    dest[4] = xy - wz;
    dest[5] = 1.0f - xx - zz;
    dest[6] = yz + wx;
    dest[7] = 0.0f;

    dest[8] = xz + wy;
    dest[9] = yz - wx;
    dest[10] = 1.0f - yy - xx;
    dest[11] = 0.0f;

    dest[12] = 0.0f;
    dest[13] = 0.0f;
    dest[14] = 0.0f;
    dest[15] = 1.0f;
}

inline quaternion &quaternion::fromAngleAxis(float angle, const vector3df &axis)
{
    const float halfAngle = 0.5f * angle;
    const float sine = sinf(halfAngle);
    W = cosf(halfAngle);
    X = sine * axis.X;
    Y = sine * axis.Y;
    Z = sine * axis.Z;
    return *this;
}

inline quaternion &quaternion::rotationFromTo(const vector3df &from, const vector3df &to)
{
    vector3df v0 = from;
    vector3df v1 = to;
    v0.normalize();
    v1.normalize();

    const float d = v0.X * v1.X + v0.Y * v1.Y + v0.Z * v1.Z;
    if (d >= 1.0f)
        return makeIdentity();
    if (d <= -1.0f) {
        vector3df axis;
        axis = from.crossProduct(vector3df(1.0f, 0.0f, 0.0f));
        if (axis.getLengthSQ() == 0.0f)
            axis = from.crossProduct(vector3df(0.0f, 1.0f, 0.0f));
        axis.normalize();
        return fromAngleAxis(PI, axis);
    }

    const float s = sqrtf((1.0f + d) * 2.0f);
    const float invs = 1.0f / s;
    const vector3df c(v0.Y * v1.Z - v0.Z * v1.Y, v0.Z * v1.X - v0.X * v1.Z, v0.X * v1.Y - v0.Y * v1.X);
    X = c.X * invs;
    Y = c.Y * invs;
    Z = c.Z * invs;
    W = s * 0.5f;
    return *this;
}

inline void quaternion::toEulerDegree(vector3df &euler) const
{
    matrix4 matrix;
    memset(&matrix, 0, 64);
    matrix.M[0] = 1.0f;
    matrix.M[5] = 1.0f;
    matrix.M[10] = 1.0f;
    matrix.M[15] = 1.0f;
    matrix.definitelyIdentityMatrix = true;
    getMatrix(matrix);
    euler = matrix.getRotationDegrees();
}

}}

inline EvBulletTravel::EvBulletTravel(const glitch::core::vector3df &from, const glitch::core::vector3df &to, float unk1, int unk2, float radius, void *object, void *shooter, int unk3)
    : IEvent(0x1C)
    , m_from(from)
    , m_to(to)
    , m_unk_20(unk1)
    , m_unk_24(unk2)
    , m_radius(radius)
    , m_unk_2C(object)
    , m_shooter(shooter)
    , m_unk_34(unk3)
{
    if (!object)
        printf("assert %s failed(%d) %s\n", "obj", 37, "../../src/Game/Events/EvBulletTravel.h");
}

DEFINED_IN_HEADER(CComponentBullet::~CComponentBullet() {})

void CComponentBullet::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_1C.push_back(CContainerSurface());
        m_unk_1C.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_28 = stream->ReadInt();
    m_unk_2C = stream->ReadInt();
    m_unk_30 = stream->ReadInt();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadChar() != '\0';
}

CComponentBullet::CComponentBullet()
{
}

int EvBulletTravel::GetSize() const
{
    return sizeof(EvBulletTravel);
}

static inline bool CanPierce(const CBulletComponent *bullet, int material)
{
    if (material == MATERIAL_UNKNOWN || material == MATERIAL_NONE)
        return false;
    for (std::vector<CContainerSurface>::const_iterator surface = bullet->m_componentBullet->m_unk_1C.begin(); surface != bullet->m_componentBullet->m_unk_1C.end(); ++surface) {
        if (surface->m_unk_0 == material)
            return true;
    }
    return false;
}

void CBulletComponent::Update(int milliseconds)
{
    const bool isFlying = UpdateBullet(milliseconds);
    m_bulletSceneNode->setPosition(m_unk_10);
    m_gameObject->SetPosition(m_unk_10);

    if (!m_unk_C4 && !m_unk_74->m_unk_175) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        const glitch::core::vector3df ear = player->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, player->GetHeight() * 0.8f);
        const glitch::core::line3df path(m_gameObject->m_unk_C0, m_gameObject->m_unk_58);
        const glitch::core::vector3df direction = path.getVector();
        if ((ear - path.start).dotProduct(direction) > 0.0f) {
            if ((ear - path.end).dotProduct(direction) < 0.0f) {
                const glitch::core::vector3df closest = path.getClosestPoint(ear);
                if ((closest - ear).getLength() < 100.0f) {
                    m_unk_C4 = true;
                    PlayEventAt("env_bi_whiz", m_gameObject->GetSceneNode()->getAbsolutePosition());
                }
            }
        }
    }

    if (isFlying) {
        if (!m_unk_48) {
            GlobalEventManager::GetInstance()->raiseSync(EvBulletTravel(m_unk_1C, m_unk_10, m_unk_BC, m_unk_B0, 0.0f, m_unk_74, m_gameObject, m_unk_B4));
        }

        if (m_unk_74->m_unk_175) {
            if (!CBulletTime::GetInstance()->IsActive() && m_weaponType != WEAPON_TRACER)
                m_gameObject->PlayAnimation("trail", ANIMATION_FLAGS);
            else
                m_gameObject->PlayAnimation("start", ANIMATION_FLAGS);
            m_bulletSceneNode->setVisible(false);
            m_gameObject->SetVisible(m_unk_AD);
        } else if (m_weaponType == WEAPON_TRACER) {
            m_gameObject->PlayAnimation("start", ANIMATION_FLAGS);
            m_bulletSceneNode->setVisible(false);
            m_gameObject->SetVisible(m_unk_AD);
        } else if (m_weaponType == WEAPON_KNIFE || m_weaponType == WEAPON_GRENADE) {
            m_bulletSceneNode->setVisible(false);
            m_gameObject->SetVisible(m_unk_AD);
        } else {
            m_bulletSceneNode->setVisible(m_unk_AD && !CBulletTime::GetInstance()->IsActive());
            m_gameObject->SetVisible(m_unk_AD && CBulletTime::GetInstance()->IsActive());
        }
        return;
    }

    if (!Application::GetInstance()->m_unk_AF) {
        std::string event = GetImpactEvent(m_unk_78);
        if (m_unk_C6 && !event.empty()) {
            if ((m_unk_10 - CLevel::GetLevel()->GetPlayer()->GetSceneNode()->getAbsolutePosition()).getLength() < 3000.0f)
                VoxSoundManager::GetInstance()->PlayEvent(event.c_str(), m_unk_10, 0);
        }
    }

    if (m_componentBullet->m_unk_2C > 0) {
        if (!MpManager::GetInstance()->IsMultiplayerGame() || MpManager::GetInstance()->IsServer()) {
            if (m_unk_78 != MATERIAL_UNKNOWN && m_unk_78 != MATERIAL_NONE) {
                CGameObject *explosion = CLevel::GetLevel()->GetElementById(m_componentBullet->m_unk_2C, true, false);
                if (explosion)
                    TriggerExplosion(explosion);
            }
        }
    } else if (!Application::GetInstance()->m_unk_AF) {
        CGameObject *impact = NULL;
        switch (m_unk_78) {
        case 3:
            impact = CLevel::GetLevel()->GetElementById(ELEMENT_IMPACT_FABRIC, true, false);
            break;
        case 1:
        case 2:
        case 9:
        case 13:
        case 15:
        case 16:
            impact = CLevel::GetLevel()->GetElementById(ELEMENT_IMPACT_GROUND, true, false);
            break;
        case 4:
        case 5:
            impact = CLevel::GetLevel()->GetElementById(ELEMENT_IMPACT_CERAMIC, true, false);
            break;
        case 6:
        case 7:
        case 12:
        case 14:
            impact = CLevel::GetLevel()->GetElementById(ELEMENT_IMPACT_WOOD, true, false);
            break;
        case 8:
        case 17:
            impact = CLevel::GetLevel()->GetElementById(ELEMENT_IMPACT_METAL, true, false);
            break;
        }
        if (impact)
            TriggerExplosion(impact);
    }

    const bool canPierce = CanPierce(this, m_unk_78) && m_unk_B8 > 0;
    if (canPierce) {
        --m_unk_B8;
        m_unk_7C = m_unk_88;
        m_unk_88 = m_unk_88 + m_unk_94 * 10000.0f;
        Launch(m_unk_7C, m_unk_88, m_unk_AC, m_unk_B0, m_unk_74, m_unk_A0, m_unk_B4, m_unk_BC, m_unk_AD, 0, true);
        return;
    }

    if (m_unk_78 != MATERIAL_UNKNOWN && m_unk_78 != MATERIAL_NONE) {
        if (!MpManager::GetInstance()->IsMultiplayerGame() || (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer())) {
            if (m_componentBullet->m_unk_2C > 0) {
                const char *sounds[4] = {"sfx_grenade_explosion_1", "sfx_grenade_explosion_2", "sfx_grenade_explosion_3", "sfx_grenade_explosion_4"};
                VoxSoundManager::GetInstance()->Play(sounds[random(0, 3)], m_gameObject->m_unk_58, 0, false);
            }
            ApplySplashDamage();
        }
    }
    Remove();
}

void CBulletComponent::OnEnemyHit()
{
    ApplySplashDamage();
    int number = m_componentBullet->m_unk_2C;
    if (number >= 1) {
        CGameObject *gameObject = CLevel::GetLevel()->GetElementById(number, true, false);
        if (gameObject)
            TriggerExplosion(gameObject);
    }
}

void CBulletComponent::ApplySplashDamage()
{
    const float radius = static_cast<float>(m_componentBullet->m_unk_30);
    if (radius < 0.01f || m_componentBullet->m_unk_38 < 0.01f)
        return;

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        if (MpManager::GetInstance()->IsServer()) {
            for (int i = 0; i < MAX_PLAYERS; ++i) {
                CGameObject *gameObject = MpManager::GetInstance()->m_unk_4510[i]->m_gameObject;
                if (gameObject->m_unk_13C)
                    DamageSingleObject(gameObject);
            }
        }
        return;
    }

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    DamageSingleObject(player);

    CZonesManager *manager = CZonesManager::GetInstance();
    for (std::vector<CZone *>::const_iterator zone = manager->m_unk_24.begin(); zone != manager->m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_8C > 0) {
            std::vector<CGameObject *> &objects = (*zone)->m_unk_54;
            for (std::vector<CGameObject *>::const_iterator object = objects.begin(); object != objects.end(); object++) {
                if (player != *object)
                    DamageSingleObject(*object);
            }
        }
    }
}

void CBulletComponent::DamageSingleObject(CGameObject *target)
{
    if (m_gameObject == target)
        return;
    bool ok = false;
    if (!target || target->m_unk_13C)
        ok = true;
    if (ok) {
        const float distance = (m_gameObject->m_unk_58 - target->m_unk_58).getLength();
        bool isWeak = false;
        if (target->m_unk_F0)
            isWeak = target->m_unk_F0->GetMood() == MOOD_9 || target->m_unk_F0->GetMood() == MOOD_4;
        const float radius = static_cast<float>(m_componentBullet->m_unk_30);
        if (radius >= distance) {
            const float maximum = m_componentBullet->m_unk_34;
            const float minimum = m_componentBullet->m_unk_38;
            float amount;
            if (radius == 0.0f)
                amount = (maximum + minimum) * 0.5f;
            else
                amount = distance / radius * (maximum - minimum) + minimum;
            if (isWeak)
                amount = 20.0f;

            CDamage damage(amount);
            damage.m_gameObject = m_unk_74;
            damage.m_unk_4 = DAMAGE_SPLASH;
            damage.m_unk_10 = m_gameObject->m_unk_58;

            if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer()) {
                MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(target);
                if (player) {
                    MpPlayer *shooter = MpManager::GetInstance()->GetMpPlayer(damage.m_gameObject);
                    if (shooter) {
                        if (shooter->m_unk_C == MpManager::GetInstance()->m_unk_4) {
                            damage.m_unk_8 = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponID();
                        } else {
                            RemotePlayerComponent *component = shooter->GetRemotePlayerComponent();
                            if (component)
                                damage.m_unk_8 = component->GetCurrentWeaponId();
                        }
                    }
                    if (MpManager::GetInstance()->MP_MatchStarted()) {
                        RemotePlayerComponent *component = player->GetRemotePlayerComponent();
                        if (component && !component->IsInvulnerable()) {
                            target->ReceiveDamage(damage);
                            MpManager::GetInstance()->MP_ServerAddDamageMessage(target, damage);
                        }
                    }
                }
            } else {
                target->ReceiveDamage(damage);
            }
        }
    }
}

void CBulletComponent::Launch(const glitch::core::vector3df &from, const glitch::core::vector3df &to, bool isStraight, int damage, CGameObject *sender, glitch::core::vector3df spread, int range, float strength, bool isVisible, int weaponType, bool hasSound)
{
    m_unk_C4 = false;
    m_hasDodgedThisBullet = false;
    m_unk_C6 = hasSound;

    int speed;
    if (CBulletTime::GetInstance()->IsActive())
        speed = m_componentBullet->m_unk_C + (sender->m_unk_175 && weaponType != WEAPON_TRACER ? INSTANT_SPEED : 0);
    else
        speed = m_componentBullet->m_unk_8;
    if (weaponType == WEAPON_INSTANT)
        speed = INSTANT_SPEED;
    if (MpManager::GetInstance()->IsMultiplayerGame())
        speed += MULTIPLAYER_EXTRA_SPEED;

    if (!sender)
        printf("assert %s failed(%d) %s\n", "pSender", 446, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Weapons/BulletComponent.cpp");

    CBullet::Launch(from, to, isStraight, static_cast<float>(speed), spread, 0.0f, range, strength);
    m_weaponType = weaponType;

    glitch::core::vector3df direction = m_unk_4;
    m_unk_94 = direction;
    m_unk_94 = m_unk_94.normalize();
    direction *= static_cast<float>(m_componentBullet->m_unk_14);

    m_unk_74 = sender;
    m_unk_B0 = damage;
    m_unk_7C = from;
    m_unk_88 = to;
    m_unk_A0 = spread;
    m_unk_AC = isStraight;
    m_unk_AD = isVisible;
    m_unk_B4 = range;
    m_unk_BC = strength;

    if (m_weaponType == WEAPON_TRACER) {
        m_unk_C8 = CLevel::GetLevel()->GetElementById(ELEMENT_TRACER, true, false);
        m_unk_C8->SetVisible(true);
        CEffectComponent *effect = static_cast<CEffectComponent *>(m_unk_C8->GetComponent(COMPONENT_EFFECT));
        if (effect) {
            m_unk_C8->SetPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->GetSceneNode()->addChild(m_unk_C8->GetSceneNode());
            effect->SetVisible(true);
            effect->Restart(false);
        }
    }

    UpdateBullet(static_cast<unsigned int>(m_componentBullet->m_unk_14 / m_unk_40));
    if (!m_unk_48) {
        EvBulletTravel travel(m_unk_1C, m_unk_10, m_unk_BC, m_unk_B0, 0.0f, m_unk_74, m_gameObject, range);
        GlobalEventManager::GetInstance()->raiseSync(travel);
    }

    m_bulletSceneNode->setPosition(m_unk_10);
    m_bulletSceneNode->setDirection(direction);
    m_bulletSceneNode->setVisible(isVisible);
    m_gameObject->SetPosition(m_unk_10);

    glitch::core::vector3df rotation(0.0f, 0.0f, 0.0f);
    glitch::core::quaternion orientation;
    orientation.rotationFromTo(glitch::core::vector3df(0.0f, 1.0f, 0.0f), m_unk_88 - m_unk_7C);
    orientation.toEulerDegree(rotation);
    rotation *= glitch::core::DEGTORAD;
    m_gameObject->SetRotation(rotation * glitch::core::RADTODEG);

    if (m_unk_74->m_unk_175) {
        m_gameObject->PlayAnimation(CBulletTime::GetInstance()->IsActive() ? "start" : "trail", ANIMATION_FLAGS);
        m_bulletSceneNode->setVisible(false);
        m_gameObject->SetVisible(m_unk_AD);
    } else {
        CLevel::GetLevel()->m_unk_1F4 = true;
        m_gameObject->PlayAnimation("start", ANIMATION_FLAGS);
        if (m_weaponType == WEAPON_KNIFE || m_weaponType == WEAPON_GRENADE) {
            m_bulletSceneNode->setVisible(false);
            m_gameObject->SetVisible(m_unk_AD);
        } else {
            m_bulletSceneNode->setVisible(m_unk_AD && !CBulletTime::GetInstance()->IsActive());
            m_gameObject->SetVisible(m_unk_AD && CBulletTime::GetInstance()->IsActive());
        }
    }
}

void CBulletComponent::TriggerExplosion(CGameObject *explosion)
{
    CEffectComponent *effect = static_cast<CEffectComponent *>(explosion->GetComponent(COMPONENT_EFFECT));
    if (effect) {
        CGlobalRootSceneNode *root = g_sceneManager->m_globalRootSceneNode;
        root->addChild(explosion->GetSceneNode());
        explosion->SetPosition(m_unk_10);
        effect->SetVisible(true);
        effect->Restart(false);
    }

    if (m_componentBullet->m_unk_2C > 0) {
        if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer())
            MpManager::GetInstance()->MP_ServerAddBulletEffectMessage(explosion->m_unk_7C, m_unk_10);
    }
}

CBulletComponent::CBulletComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_78(MATERIAL_UNKNOWN)
    , m_unk_7C(0.0f, 0.0f, 0.0f)
    , m_unk_88(0.0f, 0.0f, 0.0f)
    , m_unk_94(0.0f, 0.0f, 0.0f)
    , m_unk_A0(0.0f, 0.0f, 0.0f)
    , m_weaponType(0)
    , m_unk_C4(false)
    , m_hasDodgedThisBullet(false)
    , m_unk_C6(true)
    , m_unk_C8(NULL)
{
    CGlobalRootSceneNode *root = g_sceneManager->m_globalRootSceneNode;
    m_bulletSceneNode = new CBulletSceneNode(root);
    m_bulletSceneNode->setVisible(false);
    m_unk_C4 = false;
    m_hasDodgedThisBullet = false;
    GlobalEventManager::GetInstance()->attach(EVENT_OBJECT_REMOVED, this);
}

CBulletComponent::~CBulletComponent()
{
    if (m_componentBullet && m_componentBullet != m_unk_8) {
        delete m_componentBullet;
        m_componentBullet = NULL;
    }
    if (m_bulletSceneNode) {
        m_bulletSceneNode->remove();
        m_bulletSceneNode->drop();
    }
    GlobalEventManager::GetInstance()->detach(EVENT_OBJECT_REMOVED, this);
}

void CBulletComponent::ReInit()
{
    boost::intrusive_ptr<glitch::video::ITexture> texture = g_device->m_nullDriver->m_textureManager->getTexture(m_componentBullet->m_unk_4.c_str(), NULL);
    m_bulletSceneNode->initNode(texture, m_componentBullet->m_unk_10 * 8, m_componentBullet->m_unk_14);
    m_unk_C4 = false;
    m_hasDodgedThisBullet = false;
    m_unk_C8 = NULL;
    m_unk_74 = NULL;
}

void CBulletComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentBullet = new CComponentBullet();
        m_componentBullet->Load(stream);
    } else {
        m_componentBullet = static_cast<CComponentBullet *>(m_unk_8);
    }
    m_unk_B8 = m_componentBullet->m_unk_18;
    ReInit();
}

void CBulletComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 == EVENT_OBJECT_REMOVED && m_unk_74 == static_cast<const EvObjectRemoved *>(event)->m_object) {
        if (m_unk_C8) {
            m_unk_C8->SetVisible(false);
            m_unk_C8->ReqInvalidate();
        }
        Remove();
    }
}

void CBulletComponent::Remove()
{
    m_bulletSceneNode->setVisible(false);
    m_unk_C4 = false;
    m_hasDodgedThisBullet = false;
    m_gameObject->ReqInvalidate();
    m_unk_B8 = m_componentBullet->m_unk_18;
}

int CBulletComponent::GetSenderTeam() const
{
    if (!m_unk_74)
        return -1;
    CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(m_unk_74->GetComponent(COMPONENT_SOLDIER_AI));
    if (soldier)
        return soldier->GetTeam();
    return 0;
}

void CBulletComponent::SetBulletDodged(bool dodged)
{
    m_hasDodgedThisBullet = dodged;
}

bool CBulletComponent::HasDodgedThisBullet()
{
    return m_hasDodgedThisBullet;
}

int CBulletComponent::GetWeaponType()
{
    return m_weaponType;
}

void CBulletComponent::Init()
{
    ReInit();
}

int CBulletComponent::GetType() const
{
    return COMPONENT_BULLET;
}

void CBulletComponent::ResetComponent()
{
    m_bulletSceneNode->setVisible(false);
    m_unk_C4 = false;
    m_hasDodgedThisBullet = false;
}
