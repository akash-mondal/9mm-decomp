#include "game/MPNotifier.h"
#include "game/FlashCharacter.h"

template <>
std::deque<MPNotifier::Notification>::~deque() __attribute__((noinline));
template <>
std::deque<MPNotifier::KillNotification>::~deque() __attribute__((noinline));
template <>
void std::_Deque_base<MPNotifier::Notification,
                      std::allocator<MPNotifier::Notification> >::_M_initialize_map(
    std::size_t)
    __attribute__((noinline));
template <>
void std::_Deque_base<MPNotifier::KillNotification,
                      std::allocator<MPNotifier::KillNotification> >::_M_initialize_map(
    std::size_t)
    __attribute__((noinline));
template <>
void std::deque<MPNotifier::KillNotification>::push_back(
    const MPNotifier::KillNotification &) __attribute__((noinline));

void MPNotifier::Init()
{
    m_unk_84->SetVisible(true);
    m_unk_88->SetVisible(true);
}

void MPNotifier::ShowNotification(const MPNotifier::Notification &notification)
{
    m_unk_78->SetVisible(true);
    m_unk_78->SetText(reinterpret_cast<const char *>(&notification), false);
}

void MPNotifier::ShowXPNotification(const MPNotifier::Notification &notification)
{
    m_unk_7C->SetVisible(true);
    m_unk_7C->SetText(reinterpret_cast<const char *>(&notification), false);
}

MPNotifier::~MPNotifier()
{
    delete m_unk_78;
    m_unk_78 = 0;

    delete m_unk_7C;
    m_unk_7C = 0;

    delete m_unk_80;
    m_unk_80 = 0;

    delete m_unk_84;
    m_unk_84 = 0;

    delete m_unk_88;
    m_unk_88 = 0;
}

MPNotifier::MPNotifier()
    : m_unk_78(0)
    , m_unk_7C(0)
    , m_unk_80(0)
    , m_unk_84(0)
    , m_unk_88(0)
    , m_unk_8C(0)
{
}

void MPNotifier::AddKillNotification(int first, int second, int third, bool flag)
{
    KillNotification notification;
    notification.m_unk_0 = first;
    notification.m_unk_4 = second;
    notification.m_unk_8 = third;
    notification.m_unk_C = 2500;
    notification.m_unk_10 = flag;
    m_unk_50.push_back(notification);
    ShowKillNotification(m_unk_50.front());
}
