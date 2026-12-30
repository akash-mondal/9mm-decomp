#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

template <>
int &std::map<long, int>::operator[](const long &) __attribute__((noinline));

template <>
std::map<long, int>::size_type
std::_Rb_tree<long, std::pair<const long, int>, std::_Select1st<std::pair<const long, int> >,
              std::less<long>, std::allocator<std::pair<const long, int> > >::erase(
    const long &) __attribute__((noinline));

template <>
void std::_Rb_tree<long, std::pair<const long, int>, std::_Select1st<std::pair<const long, int> >,
                   std::less<long>, std::allocator<std::pair<const long, int> > >::_M_erase(
    std::_Rb_tree_node<std::pair<const long, int> > *) __attribute__((noinline));

template <>
std::deque<std::pair<float, int> >::~deque() __attribute__((noinline));

template <>
std::deque<std::pair<glitch::core::vector3df, int> >::~deque() __attribute__((noinline));

template <>
std::deque<glitch::core::vector3df>::~deque() __attribute__((noinline));

#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/EvTouchScreenPress.h"
#include "game/EvTouchScreenMove.h"
#include "game/C9mmSceneManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include <algorithm>

extern C9mmSceneManager *g_sceneManager;
extern const char *kMeleeCamNode;

struct FlashManager {
    static FlashManager *GetInstance();
    int GetDepth() const;
};

template <>
std::vector<CGameCamera::ShakeEffect>::~vector() __attribute__((noinline));

void CGameCamera::setTarget(CGameObject *target, float, float distance,
                            const glitch::core::vector3df &)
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
    const volatile void *camera = this;
    if (camera == nullptr)
        return;

    if (FlashManager::GetInstance()->GetDepth() != 1)
        return;

    const EEventId eventId = static_cast<EEventId>(event->m_unk_4);
    switch (eventId) {
    case EVENT_TOUCH_PRESS: {
        const EvTouchScreenPress *press = static_cast<const EvTouchScreenPress *>(event);
        if (press->m_isPressed)
            m_unk_3C4[press->m_touchId] = press->m_x;
        else
            m_unk_3C4.erase(press->m_touchId);
        return;
    }
    case EVENT_TOUCH_MOVE: {
        const EvTouchScreenMove *move = static_cast<const EvTouchScreenMove *>(event);
        std::map<long, int>::iterator it = m_unk_3C4.find(move->m_touchId);
        if (it == m_unk_3C4.end())
            return;

        float roll = m_unk_3DC + static_cast<float>(move->m_x - it->second) * -0.3f;
        m_unk_3DC = std::min(std::max(roll, -35.0f), 35.0f);
        it->second = move->m_x;
        return;
    }
    default:
        break;
    }
}

void CGameCamera::ActivateFromCurrentCamera()
{
    g_sceneManager->setActiveCamera(static_cast<glitch::scene::ICameraSceneNode *>(m_unk_20C));
    m_unk_39D = true;
}

CGameCamera::~CGameCamera()
{
}

void CGameCamera::SwitchToPlayerCamera()
{
    if (m_cameraState != 0)
        SetState(0);
}

void CGameCamera::StartDogFightCamera(CGameObject *first, CGameObject *second)
{
    m_unk_3A0 = first;
    m_unk_3A4 = first->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_3BC = second;
    m_unk_3C0 = second->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);

    const glitch::core::matrix4 &transform = GetSceneNode()->getAbsoluteTransformation();
    m_unk_218 = transform.M[12];
    m_unk_21C = transform.M[13];
    m_unk_220 = transform.M[14];
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3A8 = 0.0f;
    SetState(5);
}

void CGameCamera::StartMeleeCombatCamera(CGameObject *first, CGameObject *second)
{
    m_unk_3A0 = first;
    m_unk_3A4 = first->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);
    m_unk_3BC = second;
    m_unk_3C0 = second->GetSceneNode()->getSceneNodeFromUID(kMeleeCamNode);

    const glitch::core::matrix4 &transform = GetSceneNode()->getAbsoluteTransformation();
    m_unk_218 = transform.M[12];
    m_unk_21C = transform.M[13];
    m_unk_220 = transform.M[14];
    m_unk_224 = GetSceneNode()->getAbsoluteTransformation();
    m_unk_3A8 = 0.0f;
    SetState(4);
}

CGameCamera::CGameCamera()
    : CGameObject(0)
{
}
