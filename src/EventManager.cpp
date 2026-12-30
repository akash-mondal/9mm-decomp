#include "game/EventManager.h"
#include "functions.h"
#include "globals.h"
#include "game/IEvent.h"

void EventManager::OnReceiverAttached(unsigned int value, bool enabled)
{
}

void EventManager::raiseAsync(const IEvent &event)
{
    sendEvent(event);
}
