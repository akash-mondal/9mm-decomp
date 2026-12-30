#include "game/EventManager.h"
#include "functions.h"
#include "globals.h"
#include "game/IEvent.h"
#include "game/IEventRecv.h"

void EventManager::OnReceiverAttached(unsigned int value, bool enabled)
{
}

void EventManager::raiseAsync(const IEvent &event)
{
    sendEvent(event);
}

void EventManager::OnReceiverDetached(unsigned int value, bool enabled)
{
}

void EventManager::attach(unsigned int value, IEventRecv *eventRecv)
{
    EventManager::EventAssociation eventAssociation;
    eventAssociation.m_unk_0 = value;
    eventAssociation.m_unk_4 = reinterpret_cast<int>(eventRecv);
    m_unk_28.push_back(*&eventAssociation);
}
