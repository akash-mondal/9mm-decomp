#include "game/EventManager.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"
#include "game/IEventRecv.h"
#include <map>
#include <set>
#include <stdio.h>
#include <string.h>
#include <vector>

#define EVENT_MANAGER_SOURCE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EventsManager/EventManager.cpp"

GlobalEventManager *GlobalEventManager::Singleton;

void EventManager::ClearEventsFromQueue()
{
    m_unk_1C.clear();
}

void EventManager::attach(unsigned int eventId, IEventRecv *receiver)
{
    EventAssociation association;
    association.m_unk_0 = eventId;
    association.m_unk_4 = receiver;
    m_unk_28.push_back(association);
}

void EventManager::detach(unsigned int eventId, IEventRecv *receiver)
{
    EventAssociation association;
    association.m_unk_0 = eventId;
    association.m_unk_4 = receiver;
    m_unk_34.push_back(association);

    std::vector<EventAssociation>::iterator it = m_unk_28.begin();
    while (it != m_unk_28.end()) {
        if (it->m_unk_0 == eventId && it->m_unk_4 == receiver)
            it = m_unk_28.erase(it);
        else
            ++it;
    }
}

void EventManager::raiseSync(const IEvent &event)
{
    unsigned int evSize = event.GetSize();
    if (evSize > sizeof(EventHolder))
        printf("assert %s failed(%d) %s\n", "evSize <= sizeof(EventHolder)", 96, EVENT_MANAGER_SOURCE);

    EventHolder holder;
    memcpy(&holder, &event, evSize);
    m_unk_1C.push_back(holder);
}

void EventManager::sendEvent(const IEvent &event)
{
    const unsigned int eventId = event.m_unk_4;
    std::map<unsigned int, std::set<IEventRecv *> >::iterator found = m_unk_4.find(eventId);
    if (found == m_unk_4.end())
        return;

    for (std::set<IEventRecv *>::iterator it = found->second.begin(); it != found->second.end(); ++it) {
        bool isDetached = false;
        for (unsigned int i = 0; i < m_unk_34.size(); ++i) {
            if (m_unk_34[i].m_unk_0 == event.m_unk_4 && m_unk_34[i].m_unk_4 == *it) {
                isDetached = true;
                break;
            }
        }

        if (!isDetached)
            (*it)->onEvent(&event, this);
    }
}

void EventManager::raiseAsync(const IEvent &event)
{
    sendEvent(event);
}

void EventManager::internal_detach(unsigned int eventId, IEventRecv *receiver)
{
    typedef std::map<unsigned int, std::set<IEventRecv *> >::const_iterator ReceiverIterator;

    std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.find(eventId);
    if (ReceiverIterator(it) != ReceiverIterator(m_unk_4.end())) {
        it->second.erase(receiver);
        OnReceiverDetached(eventId, it->second.empty());
    }
}

EventManager::~EventManager()
{
    // the original walks over all receivers that are still attached, without doing anything with them
    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it) {
        for (std::set<IEventRecv *>::iterator receiver = it->second.begin(); receiver != it->second.end(); ++receiver) {
        }
    }
    m_unk_4.clear();
}

GlobalEventManager::~GlobalEventManager()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 32, EVENT_MANAGER_SOURCE);

    Singleton = NULL;
}

GlobalEventManager::GlobalEventManager()
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 25, EVENT_MANAGER_SOURCE);

    Singleton = this;
}

void EventManager::internal_attach(unsigned int eventId, IEventRecv *receiver)
{
    std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.find(eventId);
    bool isFirst = false;
    if (it == m_unk_4.end() || it->second.empty()) {
        m_unk_4.insert(std::make_pair(eventId, std::set<IEventRecv *>()));
        it = m_unk_4.find(eventId);
        isFirst = true;
    }

    it->second.insert(receiver);
    OnReceiverAttached(eventId, isFirst);
}

void EventManager::UpdateEvents(int)
{
    typedef std::vector<EventAssociation>::const_iterator AssociationIterator;

    for (std::vector<EventAssociation>::iterator it = m_unk_34.begin(); AssociationIterator(m_unk_34.end()) != AssociationIterator(it); ++it)
        internal_detach(it->m_unk_0, it->m_unk_4);
    m_unk_34.clear();

    for (std::vector<EventAssociation>::iterator it = m_unk_28.begin(); AssociationIterator(m_unk_28.end()) != AssociationIterator(it); ++it)
        internal_attach(it->m_unk_0, it->m_unk_4);
    m_unk_28.clear();

    int count = m_unk_1C.size();
    for (int i = 0; i < count; ++i)
        sendEvent(reinterpret_cast<const IEvent &>(m_unk_1C[i]));
    m_unk_1C.erase(m_unk_1C.begin(), m_unk_1C.begin() + count);
}

EventManager::EventManager()
{
}

void EventManager::OnReceiverAttached(unsigned int, bool)
{
}

void EventManager::OnReceiverDetached(unsigned int, bool)
{
}

void GlobalEventManager::update(float time)
{
    UpdateEvents(static_cast<int>(time));
}
