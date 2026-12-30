#include "game/CAIGroup.h"
#include "game/CGameObject.h"
#include "game/TGroupMember.h"
#include "glitch/core/vector3d.h"

extern float g_00475ffc;

CAIGroup::CAIGroup(int groupType)
{
    m_unk_0 = groupType;
    m_unk_4 = false;
    m_unk_1C = 0;
    m_gameObject = NULL;
}

void CAIGroup::Deactivate(CGameObject *gameObject)
{
    m_unk_4 = false;
    bool clearedDeferred = false;

    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it)
    {
        if (it->m_gameObject == gameObject)
        {
            it->m_unk_4 &= ~1;
            if (it->m_unk_4 & 2)
            {
                it->m_unk_4 &= ~2;
                clearedDeferred = true;
            }
        }

        if (it->m_unk_4 & 1)
            m_unk_4 = true;
    }

    if (m_unk_1C != 1 || !clearedDeferred || m_gameObject == NULL)
        return;

    CGameObject *leader = m_gameObject;
    TGroupMember *closest = NULL;
    float closestDistance = g_00475ffc;

    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it)
    {
        if ((it->m_unk_4 & 1) && !(it->m_unk_4 & 2))
        {
            CGameObject *member = it->m_gameObject;
            float deltaX = leader->m_unk_58.X - member->m_unk_58.X;
            float deltaY = leader->m_unk_58.Y - member->m_unk_58.Y;
            float deltaZ = leader->m_unk_58.Z - member->m_unk_58.Z;
            float distance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;

            if (distance < closestDistance)
            {
                closest = &*it;
                closestDistance = distance;
            }
        }
    }

    if (closest != NULL)
        closest->m_gameObject->OnEvent(0x13, &leader);
}

void CAIGroup::Activate(CGameObject *gameObject)
{
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it)
    {
        if (it->m_gameObject == gameObject)
        {
            it->m_unk_4 |= 1;
            break;
        }
    }

    m_unk_4 = true;
}

void CAIGroup::RemoveMember(CGameObject *gameObject)
{
    for (std::vector<TGroupMember>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it)
    {
        if (it->m_gameObject == gameObject)
        {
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
