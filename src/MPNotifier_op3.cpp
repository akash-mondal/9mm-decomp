#include "game/MPNotifier.h"

void MPNotifier::AddKillNotification(int killer, int victim, int weapon, bool headshot)
{
    KillNotification notification;
    notification.m_unk_C = 2500;
    notification.m_unk_0 = killer;
    notification.m_unk_4 = victim;
    notification.m_unk_8 = weapon;
    notification.m_unk_10 = headshot;
    m_unk_50.push(notification);
    ShowKillNotification(m_unk_50.front());
}
