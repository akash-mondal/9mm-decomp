// CGameCamera.cpp
#include "glitch/ps/PSConstants.h"
#include "game/CGameCamera.h"
#include "functions.h"
#include "globals.h"
#include "game/C9mmSceneManager.h"
#include "game/CAnimationComponent.h"
#include "game/CBulletTime.h"
#include "game/CCustomCameraSceneNode.h"
#include "game/CCameraShaker.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/EvTouchScreenMove.h"
#include "game/EvTouchScreenPress.h"
#include "game/FlashManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "Menus/HudState.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/scene/CEmptySceneNode.h"
#include <algorithm>
#include "game/CCollisionManager.h"
#include "game/CZonesManager.h"
#include "game/Application.h"
#include "glitch/core/vector2d.h"

bool g_noCameraRoll = false;

enum CameraState {
    CAMERA_PLAYER = 0,
    CAMERA_KILL = 2,
    CAMERA_DEATH = 3,
    CAMERA_MELEE = 4,
    CAMERA_DOG_FIGHT = 5
};

const char *kKillCamNode = "Bip01_Neck-node";
const char *kDeathCamNode = "Bip01_Neck-node";
const char *kMeleeCamNode = "Bip01_Neck-node";

const float CGameCamera::DEFAULT_FOV = 75.0f;
float CGameCamera::FOV = 75.0f;
float CGameCamera::ZNEAR = 10.0f;
float CGameCamera::ZFAR = 200000.0f;
CGameObject *CGameCamera::s_animObject;

static const float SCREEN_WIDTH = 480.0f;
static const float SCREEN_HEIGHT = 320.0f;

CGameCamera::CGameCamera()
    : CGameObject(-1)
    , m_unk_20C(NULL)
    , m_unk_210(NULL)
    , m_unk_24C(false)
    , m_unk_25C(0.0f)
    , m_unk_268(0)
    , m_unk_384(NULL)
    , m_unk_388(NULL)
    , m_unk_38C(NULL)
    , m_unk_390(1.0f / 3.0f)
    , m_unk_394(0.35f)
    , m_cameraState(CAMERA_PLAYER)
    , m_unk_39C(true)
    , m_unk_39D(false)
    , m_unk_3DC(0.0f)
    , m_unk_3E0(false)
{
}

CGameCamera::~CGameCamera()
{
}

void CGameCamera::Init()
{
    glitch::scene::ISceneNode *root = g_sceneManager->m_name;
    root->addChild(GetSceneNode());
    CGameObject::Init(NULL);
    m_unk_20C = static_cast<glitch::scene::ICameraSceneNode *>(const_cast<glitch::scene::ISceneNode *>(GetColladaCameraFromVisualScene(GetSceneNode(), NULL)));
    g_sceneManager->switchToNormalCamera();
    ResetCamera();
}

void CGameCamera::InitCamera(glitch::collada::CCameraSceneNode *camera)
{
    if (m_unk_20C && camera) {
        camera->setFarValue(m_unk_20C->getFarValue());
        camera->setNearValue(m_unk_20C->getNearValue());
    }
}

void CGameCamera::SetDrawDistance()
{
    m_unk_20C->setFarValue(ZFAR);
}

int CGameCamera::GetCameraState()
{
    return m_cameraState;
}

void CGameCamera::SetDirectionToReach(const glitch::core::vector3df &, const glitch::core::vector3df &, float, bool)
{
}

void CGameCamera::SwitchAnim()
{
}

bool CGameCamera::IsActiveCamera()
{
    return g_sceneManager->m_cameraSceneNode == m_unk_20C;
}

void CGameCamera::SetRotation(const glitch::core::quaternion &)
{
}

void CGameCamera::SetFovInterpolation(float target, float speed)
{
    m_unk_260 = target * SCREEN_HEIGHT / SCREEN_WIDTH * glitch::core::DEGTORAD;
    m_unk_25C = speed * SCREEN_HEIGHT / SCREEN_WIDTH * glitch::core::DEGTORAD;
}

void CGameCamera::UpdateFOV(int milliseconds)
{
    if (m_unk_25C > 0.0f) {
        const float current = m_unk_20C->getFOV();
        if (current != m_unk_260) {
            const float seconds = milliseconds * 0.001f;
            float fov;
            if (m_unk_260 > current)
                fov = std::min(current + seconds * m_unk_25C, m_unk_260);
            else
                fov = std::max(current - seconds * m_unk_25C, m_unk_260);
            m_unk_20C->setFOV(fov);
            m_unk_264 = fov / (50.0f * glitch::core::DEGTORAD);
        }
    }
}

void CGameCamera::ResetInterpolation()
{
    m_unk_39D = true;
}

void CGameCamera::ResetCamera()
{
    if (CLevel::s_bThirdPersonCamera) {
        m_unk_39C = true;
        m_unk_390 = 1.0f / 3.0f;
        m_unk_394 = 0.35f;
        m_unk_26C.clear();
        m_unk_294.clear();
        static_cast<CCustomCameraSceneNode *>(m_unk_20C)->m_unk_380 = false;
        m_unk_39D = true;
    }

    m_unk_64.Z = 0.0f;
    m_unk_64.X = 0.0f;
    m_unk_64.Y = 0.0f;
    FOV = DEFAULT_FOV;
    m_unk_20C->setUpVector(glitch::core::vector3df(0.0f, 0.0f, 1.0f));
    m_unk_20C->setFOV(SCREEN_HEIGHT * FOV / SCREEN_WIDTH * glitch::core::DEGTORAD);
    m_unk_264 = FOV / 75.0f;
    m_unk_20C->setFarValue(ZFAR);
    m_unk_20C->setNearValue(ZNEAR);
    m_unk_25C = 0.0f;
}

void CGameCamera::PlayCameraAnimation(int animation, bool isLooping)
{
    if (m_animationComponent) {
        m_animationComponent->PlayAnimation(animation, 0);
        if (m_animationComponent->m_unk_14)
            m_animationComponent->m_controllers[0].m_unk_34 = isLooping;
    }
}

void CGameCamera::StartShakeEffect(int duration, float strength, float frequency)
{
    ShakeEffect shakeEffect;
    shakeEffect.m_unk_8 = duration;
    shakeEffect.m_unk_0 = strength;
    shakeEffect.m_unk_4 = frequency;
    m_unk_294.push_back(shakeEffect);
}

void CGameCamera::setTarget(CGameObject *target, float, float distance, const glitch::core::vector3df &)
{
    m_unk_210 = target;
    if (CLevel::s_bThirdPersonCamera) {
        m_unk_384 = target->GetSceneNode()->getSceneNodeFromUID("Bip01_R_UpperArm-node");
        m_unk_388 = m_unk_210->GetSceneNode()->getSceneNodeFromUID("Bip01_Neck-node");
        m_unk_38C = m_unk_210->GetSceneNode()->getSceneNodeFromUID("Bip01_Head-node");
        m_unk_2AC = target->m_unk_58;
        m_unk_39D = true;
    }
    m_unk_214 = distance;
}

void CGameCamera::onEvent(const IEvent *event, const EventManager *)
{
    if (FlashManager::GetInstance()->GetDepth() != 1)
        return;

    if (event->m_unk_4 == EVENT_TOUCH_PRESS) {
        const EvTouchScreenPress *press = static_cast<const EvTouchScreenPress *>(event);
        if (press->m_isPressed)
            m_unk_3C4[press->m_touchId] = press->m_x;
        else
            m_unk_3C4.erase(press->m_touchId);
    } else if (event->m_unk_4 == EVENT_TOUCH_MOVE) {
        const EvTouchScreenMove *move = static_cast<const EvTouchScreenMove *>(event);
        std::map<long, int>::iterator touch = m_unk_3C4.find(move->m_touchId);
        if (touch != m_unk_3C4.end()) {
            m_unk_3DC = glitch::core::min_(std::max(m_unk_3DC + (move->m_x - touch->second) * -0.3f, -35.0f), 35.0f);
            touch->second = move->m_x;
        }
    }
}

void CGameCamera::ActivateFromCurrentCamera()
{
    g_sceneManager->setActiveCamera(m_unk_20C);
    m_unk_39D = true;
}

void CGameCamera::UpdateListenerPosition(bool isOwnNode)
{
    glitch::scene::ISceneNode *node = isOwnNode ? GetSceneNode() : g_sceneManager->m_cameraSceneNode;
    node->updateAbsolutePosition(true);

    const glitch::core::vector3df position = node->getAbsolutePosition();
    glitch::core::vector3df forward(0.0f, 1.0f, 0.0f);
    glitch::core::vector3df up(0.0f, 0.0f, 1.0f);
    const glitch::core::matrix4 &transformation = node->getAbsoluteTransformation();
    transformation.rotateVect(forward);
    transformation.rotateVect(up);
    VoxSoundManager::GetInstance()->SetListenerPos(position, forward, up);
}

void CGameCamera::SetState(int state)
{
    switch (m_cameraState) {
    case CAMERA_KILL:
        if (FlashManager::GetInstance()->GetHud()) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowAll();
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(true);
        }
        break;
    case CAMERA_DEATH:
        if (FlashManager::GetInstance()->GetHud() && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowAll();
        if (!m_unk_3B8)
            CBulletTime::GetInstance()->Deactivate();
        break;
    }

    switch (state) {
    case CAMERA_KILL:
        CCameraShaker::GetInstance()->Reset();
        if (FlashManager::GetInstance()->GetHud()) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideAll();
            if (!m_unk_3E0)
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowKillerInfo();
            m_unk_3E0 = false;
        }
        break;
    case CAMERA_DEATH:
        CCameraShaker::GetInstance()->Reset();
        if (FlashManager::GetInstance()->GetHud())
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideAll();
        break;
    }
    m_cameraState = state;
}

void CGameCamera::SwitchToPlayerCamera()
{
    if (m_cameraState != CAMERA_PLAYER)
        SetState(CAMERA_PLAYER);
}

void CGameCamera::StartDogFightCamera(CGameObject *first, CGameObject *second)
{
    m_unk_3A0 = first;
    m_unk_3A4 = first->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_3BC = second;
    m_unk_3C0 = second->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_218 = GetSceneNode()->getAbsoluteTransformation().getTranslation();
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3A8 = 0.0f;
    SetState(CAMERA_DOG_FIGHT);
}

void CGameCamera::StartMeleeCombatCamera(CGameObject *first, CGameObject *second)
{
    m_unk_3A0 = first;
    m_unk_3A4 = first->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_3BC = second;
    m_unk_3C0 = second->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_218 = GetSceneNode()->getAbsoluteTransformation().getTranslation();
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3A8 = 0.0f;
    SetState(CAMERA_MELEE);
}

void CGameCamera::StartDeathCamera(CGameObject *victim)
{
    if (!victim || !victim->GetSceneNode())
        return;

    m_unk_3A0 = victim;
    m_unk_3A4 = victim->GetSceneNode()->getSceneNodeFromUID(kDeathCamNode);
    if (!m_unk_3A4)
        return;

    m_unk_218 = GetSceneNode()->getAbsoluteTransformation().getTranslation();
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3B0 = getRand(-45.0f, 45.0f);
    m_unk_3AC = getRand(100.0f, 150.0f);
    m_unk_3B4 = getRand(20.0f, 30.0f) * (random(2) ? 1.0f : -1.0f);
    m_unk_3A8 = 0.0f;
    m_unk_3B8 = CBulletTime::GetInstance()->IsActive();
    CBulletTime::GetInstance()->Activate(false);
    SetState(CAMERA_DEATH);
}

void CGameCamera::StartKillCamera(CGameObject *killer, bool isInfoHidden)
{
    if (!killer || !killer->GetSceneNode())
        return;

    m_unk_3E0 = isInfoHidden;
    m_unk_3A0 = killer;
    m_unk_3A4 = killer->GetSceneNode()->getSceneNodeFromUID(kDeathCamNode);
    if (!m_unk_3A4)
        return;

    m_unk_218 = GetSceneNode()->getAbsoluteTransformation().getTranslation();
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3B0 = getRand(-45.0f, 45.0f);
    m_unk_3AC = getRand(100.0f, 150.0f);
    m_unk_3B4 = getRand(20.0f, 30.0f) * (random(2) ? 1.0f : -1.0f);
    m_unk_3A8 = 0.0f;
    SetState(CAMERA_KILL);
}

void CGameCamera::LookTo(const glitch::core::vector3df &target, int duration)
{
    m_unk_244 = duration;
    m_unk_248 = duration;
    m_unk_224 = GetSceneNode()->getRotation();

    glitch::core::vector3df direction = target - GetSceneNode()->getAbsolutePosition();
    direction.normalize();
    const glitch::core::vector3df right = direction.crossProduct(glitch::core::vector3df(0.0f, 0.0f, 1.0f));
    const glitch::core::vector3df up = right.crossProduct(m_unk_A8);
    float values[16];
    values[0] = right.X;
    values[1] = right.Y;
    values[2] = right.Z;
    values[3] = 0.0f;
    values[4] = direction.X;
    values[5] = direction.Y;
    values[6] = direction.Z;
    values[7] = 0.0f;
    values[8] = up.X;
    values[9] = up.Y;
    values[10] = up.Z;
    values[11] = 0.0f;
    values[12] = 0.0f;
    values[13] = 0.0f;
    values[14] = 0.0f;
    values[15] = 1.0f;
    glitch::core::matrix4 matrix;
    matrix.setM(values);
    m_unk_234 = matrix;
    SetState(1);
}

static const float CAMERA_RADIUS = 15.0f;
static const int SMOOTH_TIME = 250;
static const float BLEND_TIME = 800.0f;
static const float FIGHT_BLEND_TIME = 400.0f;

enum { WEAPON_CLASS_MELEE = 1 };

static inline float Interpolate(float value, float from, float to, float first, float last)
{
    if (value <= from)
        return first;
    if (value >= to)
        return last;
    return (value - from) / (to - from) * (last - first) + first;
}

static inline bool IsLeaning(const PlayerComponent *player)
{
    return player->m_unk_180 == 9 && (player->m_unk_460 == 1 || player->m_unk_460 == 2);
}

void CGameCamera::Update(int elapsed)
{
    CGameObject::Update(elapsed);

    switch (m_cameraState) {
    case 0: {
        if (!m_unk_210)
            break;

        if (s_animObject) {
            s_animObject->RotateYaw(m_unk_3DC * 0.5f);
            if (m_unk_3DC > 0.0f) {
                m_unk_3DC += m_unk_3DC * -0.003f * elapsed;
                if (m_unk_3DC < 0.0f)
                    m_unk_3DC = 0.0f;
            } else {
                m_unk_3DC += m_unk_3DC * -0.003f * elapsed;
                if (m_unk_3DC > 0.0f)
                    m_unk_3DC = 0.0f;
            }
        }

        PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_210->GetComponent(0x21));
        if (!player->m_unk_D)
            break;

        glitch::core::vector3df position = m_unk_210->m_unk_58;
        const float height = m_unk_214;
        float pitch = player->GetAimPitch();
        float yaw = player->GetAimYaw();
        float roll = 0.0f;
        if (CLevel::s_bThirdPersonCamera) {
            glitch::core::vector3df standingOffset(17.3614502f, 6.02227783f, 150.065613f);
            glitch::core::vector3df aimingOffset(15.3614502f, 10.0222778f, 153.065613f);
            standingOffset.rotateXYBy(m_unk_210->m_unk_64.Z);
            aimingOffset.rotateXYBy(m_unk_210->m_unk_64.Z);

            const bool isMoving = !(m_unk_2B8.m_value.getLength() < 5.0f) && !CLevel::GetLevel()->m_unk_71 && CLevel::GetLevel()->m_unk_6C != "weapons_room.lvc";
            m_unk_210->GetSceneNode()->updateAbsolutePosition(true);
            const int playTime = CBulletTime::GetInstance()->GetPlayTime();
            const int now = Application::GetInstance()->m_unk_70;
            const int frameTime = Application::GetInstance()->m_unk_74;

            glitch::core::vector3df referenceOffset(0.0f, 0.0f, 0.0f);
            static glitch::core::vector3df lastReferenceOffset = standingOffset;
            static bool wasCrouching = player->IsCrouching();
            static bool wasAiming = player->IsAiming();
            const bool isCrouchChanged = player->IsCrouching() != wasCrouching;
            player->IsAiming();

            if (player->IsAiming() && player->m_unk_180 != 4) {
                if (isMoving || isCrouchChanged || wasAiming) {
                    referenceOffset = m_unk_384->getAbsolutePosition() - m_unk_210->m_unk_58;
                    lastReferenceOffset = referenceOffset;
                } else {
                    referenceOffset = lastReferenceOffset;
                }
                referenceOffset.Z += 27.0f;
            } else if (player->m_unk_180 == WEAPON_CLASS_MELEE) {
                referenceOffset = m_unk_38C->getAbsolutePosition() - m_unk_210->m_unk_58;
                referenceOffset += player->GetAimVectorRight() * 25.0f;
                referenceOffset.Z += 35.0f;
                referenceOffset.Z = referenceOffset.Z > 155.0f ? 155.0f : (130.0f > referenceOffset.Z ? 130.0f : referenceOffset.Z);
            } else {
                if (isMoving || isCrouchChanged || wasAiming) {
                    referenceOffset = m_unk_384->getAbsolutePosition() - m_unk_210->m_unk_58;
                    lastReferenceOffset = referenceOffset;
                } else {
                    referenceOffset = lastReferenceOffset;
                }
                referenceOffset.Z = 175.0f;
                if (player->IsCrouching() && !player->IsSprinting()) {
                    referenceOffset.Z -= 75.0f;
                    if (player->ControlMovementActive())
                        referenceOffset.Z += 25.0f;
                }
            }

            if (m_unk_39D) {
                m_unk_318.clear(referenceOffset);
                m_unk_2B8.clear(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
                m_unk_2EC.clear(0.0f);
            } else {
                m_unk_318.smooth(referenceOffset, playTime, 0.5f, SMOOTH_TIME);
                glitch::core::vector3df velocity(0.0f, 0.0f, 0.0f);
                velocity = (m_unk_210->m_unk_58 - m_unk_210->m_unk_C0) / (elapsed * 0.001f);
                m_unk_2B8.smooth(velocity, playTime, 0.9f, 300);

                float turn = yaw - m_unk_64.Z;
                while (turn >= 180.0f)
                    turn -= 360.0f;
                while (turn < -180.0f)
                    turn += 360.0f;
                const float turnSpeed = turn / (frameTime * 0.001f);
                m_unk_2EC.smooth(turnSpeed, now, 0.5f, SMOOTH_TIME);
            }
            wasCrouching = player->IsCrouching();
            wasAiming = player->IsAiming();

            roll += Interpolate(m_unk_2EC.m_value, -360.0f, 360.0f, 10.0f, -10.0f);

            const float forwardSpeed = player->GetAimVectorFront().dotProduct(m_unk_2B8.m_value);
            float distance;
            if (forwardSpeed < 0.0f)
                distance = (forwardSpeed + 260.0f) / 260.0f * -25.0f - 185.0f;
            else
                distance = forwardSpeed / 360.0f * -35.0f - 210.0f;

            float zoom;
            if (player->m_unk_180 == WEAPON_CLASS_MELEE)
                zoom = 0.33f;
            else if (player->IsAiming())
                zoom = static_cast<int>(std::min(__builtin_fabsf(player->GetAimPitch()), 45.0f)) / 45.0f * (0.6f - 0.75f) + 0.75f;
            else if (IsLeaning(player))
                zoom = 0.4f;
            else
                zoom = static_cast<int>(std::min(__builtin_fabsf(player->GetAimPitch()), 45.0f)) / 45.0f * (0.6f - 0.9f) + 0.9f;
            distance *= zoom;

            m_unk_378 = m_unk_210->m_unk_58 + m_unk_318.m_value;
            m_unk_378.rotateXYBy(player->GetAimYawOffset(), m_unk_210->m_unk_58);
            m_unk_C0 = m_unk_2AC;

            {
                glitch::core::vector3df aimVector = player->GetAimVector();
                aimVector.rotateXYBy(3.0);
                const float nearest = -10.0f;
                distance = std::min(distance, nearest);
                const glitch::core::vector3df start = m_unk_378 + aimVector * -10.0f;
                const glitch::core::vector3df end = m_unk_378 + aimVector * distance;
                glitch::core::vector3df direction = end - start;
                glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
                CLevel::GetLevel()->m_collisionManager->CollideCameraWithWorld(start, end, CAMERA_RADIUS, hit);
                const float length = (hit - start).getLength();
                if (m_unk_39D)
                    m_unk_34C.clear(length);
                else
                    m_unk_34C.smooth(length, playTime, 0.5f, SMOOTH_TIME);
                direction.setLength(m_unk_34C.m_value);
                m_unk_2AC = start + direction;
            }

            if (m_unk_210->IsVisible()) {
                if (isMoving && player->m_unk_1D4 && m_unk_39C && m_unk_2B8.m_value.getLength() > 5.0f)
                    roll += sin(playTime * (2.0f * glitch::core::PI) * 0.001f / m_unk_390) * m_unk_394;

                if (static_cast<int>(m_unk_294.size()) != 0) {
                    float shakeX = 0.0f;
                    float shakeY = 0.0f;
                    for (std::vector<ShakeEffect>::iterator effect = m_unk_294.begin(); effect != m_unk_294.end();) {
                        effect->m_unk_8 -= elapsed;
                        if (effect->m_unk_8 > 0) {
                            if (effect->m_unk_0 > shakeX)
                                shakeX = effect->m_unk_0;
                            if (effect->m_unk_4 > shakeY)
                                shakeY = effect->m_unk_4;
                            ++effect;
                        } else {
                            effect = m_unk_294.erase(effect);
                        }
                    }
                    yaw += cos(static_cast<double>(playTime)) * shakeX;
                    pitch += sin(static_cast<double>(playTime)) * shakeY;
                }
            }
            m_unk_64.Z = yaw;
            m_unk_64.X = pitch;
            m_unk_64.Y = roll * 0.1;

            if (g_sceneManager->m_cameraSceneNode == m_unk_20C) {
                std::vector<glitch::core::vector3df> path;
                path.push_back(m_unk_210->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 10.0f));
                path.push_back(m_unk_378);
                path.push_back(m_unk_2AC);
                CZonesManager::GetInstance()->SetCamPath(path, m_unk_210->m_unk_CC);
            }
        } else {
            position.Z += height;
            m_unk_2AC = position;
            m_unk_64.Z = yaw;
            m_unk_64.X = pitch;
            m_unk_64.Y = 0.0f;
        }

        GetSceneNode()->setPosition(m_unk_2AC);
        if (g_noCameraRoll)
            m_unk_64.Y = 0.0f;
        CGameObject::SetRotation(m_unk_64);

        glitch::core::quaternion pitchRotation;
        pitchRotation.fromAngleAxis(m_unk_64.X * -glitch::core::DEGTORAD, glitch::core::vector3df(1.0f, 0.0f, 0.0f));
        glitch::core::quaternion yawRotation;
        yawRotation.fromAngleAxis(m_unk_64.Z * -glitch::core::DEGTORAD, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        glitch::core::quaternion rollRotation;
        rollRotation.fromAngleAxis(m_unk_64.Y * -glitch::core::DEGTORAD, glitch::core::vector3df(0.0f, 1.0f, 0.0f));
        const glitch::core::quaternion rotation = yawRotation * pitchRotation * rollRotation;
        GetSceneNode()->setRotation(rotation);
        m_unk_39D = false;
        break;
    }

    case 1:
        if (m_unk_244 > 0) {
            m_unk_244 -= elapsed;
            if (m_unk_244 <= 0) {
                GetSceneNode()->setRotation(m_unk_234);
            } else {
                glitch::core::quaternion rotation;
                rotation.slerp(m_unk_234, m_unk_224, static_cast<float>(m_unk_244) / static_cast<float>(m_unk_248));
                GetSceneNode()->setRotation(rotation);
            }
        }
        break;

    case 2: {
        if (m_unk_3A8 >= BLEND_TIME)
            m_unk_3B0 += elapsed * (60.0f * 0.001f);
        m_unk_3A8 += Application::GetInstance()->m_unk_74;
        const float blend = std::min(m_unk_3A8 / BLEND_TIME, 1.0f);

        glitch::core::vector3df direction = m_unk_3A0->m_unk_A8;
        direction.rotateXYBy(m_unk_3B0);
        const glitch::core::vector3df position = m_unk_218 * (1.0f - blend) + (direction * 200.0f + m_unk_3A0->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, m_unk_3AC)) * blend;
        const glitch::core::vector3df target = m_unk_3A4->getAbsolutePosition();
        glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
        if (blend < 0.9f) {
            hit = position;
        } else {
            CLevel::GetLevel()->m_collisionManager->CollideCameraWithWorld(target, position, CAMERA_RADIUS, hit);
            direction = hit - target;
            const float length = direction.getLength();
            if (length > 0.0f && length < 40.0f)
                hit = target + direction * (40.0f / length);
        }
        m_unk_2AC = hit;
        GetSceneNode()->setPosition(hit);

        if (g_sceneManager->m_cameraSceneNode == m_unk_20C) {
            std::vector<glitch::core::vector3df> path;
            path.push_back(m_unk_3A0->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 10.0f));
            path.push_back(m_unk_2AC);
            CZonesManager::GetInstance()->SetCamPath(path, m_unk_3A0->m_unk_CC);
        }

        direction = target - hit;
        m_unk_64.X = atan2(direction.Z, sqrtf(direction.X * direction.X + direction.Y * direction.Y)) * glitch::core::RADTODEG;
        m_unk_64.Z = m_unk_3A0->m_unk_64.Z + m_unk_3B0 - 180.0f;
        m_unk_64.Y = m_unk_3B4;
        CGameObject::SetRotation(m_unk_64);

        glitch::core::quaternion pitchRotation;
        pitchRotation.fromAngleAxis(m_unk_64.X * -glitch::core::DEGTORAD, glitch::core::vector3df(1.0f, 0.0f, 0.0f));
        glitch::core::quaternion yawRotation;
        yawRotation.fromAngleAxis(m_unk_64.Z * -glitch::core::DEGTORAD, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        glitch::core::quaternion rollRotation;
        rollRotation.fromAngleAxis(m_unk_64.Y * -glitch::core::DEGTORAD, glitch::core::vector3df(0.0f, 1.0f, 0.0f));
        const glitch::core::quaternion targetRotation = yawRotation * pitchRotation * rollRotation;
        glitch::core::quaternion rotation;
        rotation.slerp(m_unk_224, targetRotation, blend);
        GetSceneNode()->setRotation(rotation);
        break;
    }

    case 3: {
        if (m_unk_3A8 < 1500.0f) {
            m_unk_3A8 += Application::GetInstance()->m_unk_74;
            const float blend = std::min(m_unk_3A8 / BLEND_TIME, 1.0f);

            glitch::core::vector3df direction = m_unk_3A0->m_unk_A8;
            direction.rotateXYBy(m_unk_3B0);
            const glitch::core::vector3df eye = direction * 200.0f + m_unk_3A0->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, m_unk_3AC);
            const glitch::core::vector3df position = m_unk_218 * (1.0f - blend) + eye * blend;
            GetSceneNode()->setPosition(position);

            direction = m_unk_3A4->getAbsolutePosition() - eye;
            const float pitch = atan2(direction.Z, sqrtf(direction.X * direction.X + direction.Y * direction.Y));
            const float yaw = m_unk_3A0->m_unk_64.Z + m_unk_3B0 - 180.0f;
            const float roll = m_unk_3B4;
            glitch::core::quaternion pitchRotation;
            pitchRotation.fromAngleAxis(-pitch, glitch::core::vector3df(1.0f, 0.0f, 0.0f));
            glitch::core::quaternion yawRotation;
            yawRotation.fromAngleAxis(yaw * -glitch::core::DEGTORAD, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
            glitch::core::quaternion rollRotation;
            rollRotation.fromAngleAxis(-glitch::core::DEGTORAD * roll, glitch::core::vector3df(0.0f, 1.0f, 0.0f));
            const glitch::core::quaternion targetRotation = yawRotation * pitchRotation * rollRotation;
            glitch::core::quaternion rotation;
            rotation.slerp(m_unk_224, targetRotation, blend);
            GetSceneNode()->setRotation(rotation);
        } else {
            SetState(0);
        }
        break;
    }

    case 4: {
        m_unk_3A8 += elapsed;
        const float blend = std::min(m_unk_3A8 / FIGHT_BLEND_TIME, 1.0f);

        const glitch::core::vector3df target = (m_unk_3A4->getAbsolutePosition() + m_unk_3C0->getAbsolutePosition()) * 0.5f;
        glitch::core::vector3df eye = (m_unk_3A0->m_unk_58 + m_unk_3BC->m_unk_58) * 0.5f;
        glitch::core::vector3df direction(m_unk_3A0->m_unk_58.X - m_unk_3BC->m_unk_58.X, m_unk_3A0->m_unk_58.Y - m_unk_3BC->m_unk_58.Y, 0.0f);
        direction.normalize();
        direction.rotateXYBy(-55.0);
        eye.X += direction.X * 260.0f;
        eye.Y += direction.Y * 260.0f;
        eye.Z += 200.0f;

        const glitch::core::vector3df radius(10.0f, 10.0f, 10.0f);
        glitch::core::vector3df normal(0.0f, 0.0f, 1.0f);
        bool isColliding = false;
        glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
        CLevel::GetLevel()->m_collisionManager->CollideEllipsoidWithWorld(target, eye, radius, hit, normal, isColliding, false, false, true);
        eye = hit;
        const glitch::core::vector3df position = m_unk_218 * (1.0f - blend) + eye * blend;
        GetSceneNode()->setPosition(position);

        direction = target - eye;
        const float pitch = atan2(direction.Z, sqrtf(direction.X * direction.X + direction.Y * direction.Y));
        float yaw = -90.0 - glitch::core::vector2df(direction.X, direction.Y).getAngle();
        yaw *= -glitch::core::DEGTORAD;
        glitch::core::quaternion pitchRotation;
        pitchRotation.fromAngleAxis(-pitch, glitch::core::vector3df(1.0f, 0.0f, 0.0f));
        glitch::core::quaternion yawRotation;
        yawRotation.fromAngleAxis(yaw, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        const glitch::core::quaternion targetRotation = yawRotation * pitchRotation;
        glitch::core::quaternion rotation;
        rotation.slerp(m_unk_224, targetRotation, blend);
        GetSceneNode()->setRotation(rotation);
        break;
    }

    case 5: {
        m_unk_3A8 += elapsed;
        const float blend = std::min(m_unk_3A8 / FIGHT_BLEND_TIME, 1.0f);

        const glitch::core::vector3df target = (m_unk_3A4->getAbsolutePosition() + m_unk_3C0->getAbsolutePosition()) * 0.5f;
        glitch::core::vector3df eye = (m_unk_3A0->m_unk_58 + m_unk_3BC->m_unk_58) * 0.5f;
        glitch::core::vector3df direction(m_unk_3A0->m_unk_58.X - m_unk_3BC->m_unk_58.X, m_unk_3A0->m_unk_58.Y - m_unk_3BC->m_unk_58.Y, 0.0f);
        direction.normalize();
        direction.rotateXYBy(-130.0);
        eye.X += direction.X * 260.0f;
        eye.Y += direction.Y * 260.0f;
        eye.Z += 200.0f;

        const glitch::core::vector3df radius(10.0f, 10.0f, 10.0f);
        glitch::core::vector3df normal(0.0f, 0.0f, 1.0f);
        bool isColliding = false;
        glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
        CLevel::GetLevel()->m_collisionManager->CollideEllipsoidWithWorld(target, eye, radius, hit, normal, isColliding, false, false, true);
        eye = hit;
        const glitch::core::vector3df position = m_unk_218 * (1.0f - blend) + eye * blend;
        GetSceneNode()->setPosition(position);

        direction = target - eye;
        const float pitch = atan2(direction.Z, sqrtf(direction.X * direction.X + direction.Y * direction.Y));
        float yaw = -90.0 - glitch::core::vector2df(direction.X, direction.Y).getAngle();
        yaw *= -glitch::core::DEGTORAD;
        glitch::core::quaternion pitchRotation;
        pitchRotation.fromAngleAxis(-pitch, glitch::core::vector3df(1.0f, 0.0f, 0.0f));
        glitch::core::quaternion yawRotation;
        yawRotation.fromAngleAxis(yaw, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        const glitch::core::quaternion targetRotation = yawRotation * pitchRotation;
        glitch::core::quaternion rotation;
        rotation.slerp(m_unk_224, targetRotation, blend);
        GetSceneNode()->setRotation(rotation);
        break;
    }
    }

    UpdateListenerPosition(true);
    UpdateFOV(elapsed);
}
