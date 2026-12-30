#include "game/CAIGroup.h"
#include "game/TGroupMember.h"

void CAIGroup::RemoveMember(CGameObject *object)
{
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it) {
        if (it->m_gameObject == object) {
            m_unk_8.erase(it);
            return;
        }
    }
}
