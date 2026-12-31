#include "glitch/ps/PSConstants.h"
#include <float.h>
#include "game/CAIGroup.h"
#include "game/CGameObject.h"
#include "game/TGroupMember.h"
#include "glitch/core/vector3d.h"



void CAIGroup::Deactivate(CGameObject *gameObject)
{
    m_unk_4 = false;
    bool clearedDeferred = false;
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it) {
        if (it->m_gameObject == gameObject) {
            it->m_unk_4 &= ~TGroupMember::Active;
            if (it->Has(TGroupMember::Deferred)) {
                it->m_unk_4 &= ~TGroupMember::Deferred;
                clearedDeferred = true;
            }
        }
        if (it->Has(TGroupMember::Active))
            m_unk_4 = true;
    }

    if (m_unk_1C == 1 && clearedDeferred && m_gameObject != NULL) {
        CGameObject *target = m_gameObject;
        float closestDistance = FLT_MAX;
        TGroupMember *closest = NULL;
        for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it) {
            if (it->Has(TGroupMember::Active) && !it->Has(TGroupMember::Deferred)) {
                float distance = (target->m_unk_58 - it->m_gameObject->m_unk_58).getLengthSQ();
                if (distance < closestDistance) {
                    closestDistance = distance;
                    closest = &*it;
                }
            }
        }
        if (closest != NULL) {
            CGameObject *leader = target;
            closest->m_gameObject->OnEvent(19, &leader);
        }
    }
}

void CAIGroup::Activate(CGameObject *gameObject)
{
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it)
    {
        if (it->m_gameObject == gameObject)
        {
            it->m_unk_4 |= TGroupMember::Active;
            break;
        }
    }

    m_unk_4 = true;
}

void CAIGroup::RemoveMember(CGameObject *object)
{
    std::vector<TGroupMember>::iterator end = m_unk_8.end();
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != end; ++it) {
        if (it->m_gameObject == object) {
            m_unk_8.erase(it);
            return;
        }
    }
}

CAIGroup::~CAIGroup()
{
    m_unk_8.clear();
}

void CAIGroup::AddMember(CGameObject *gameObject)
{
    TGroupMember member;
    member.m_gameObject = gameObject;
    member.m_unk_4 = 0;
    m_unk_8.push_back(member);
}

void CAIGroup::Update(int)
{
    if (m_unk_4 && m_unk_1C == 1 && m_gameObject != NULL && m_gameObject->IsDead())
    {
        m_gameObject = NULL;
        m_unk_1C = 0;
    }
}

// place unknown
CAIGroup::CAIGroup(int groupType)
{
    m_unk_0 = groupType;
    m_unk_4 = false;
    m_unk_1C = 0;
    m_gameObject = NULL;
}
