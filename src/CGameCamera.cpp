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
            m_animationComponent->m_unk_34 = isLooping;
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
