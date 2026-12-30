#include "game/GlobalEventManager.h"

GlobalEventManager *GlobalEventManager::Singleton;

GlobalEventManager::~GlobalEventManager()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 32,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EventsManager/EventManager.cpp");

    Singleton = NULL;
}

GlobalEventManager::GlobalEventManager() : EventManager(), IUpdatable()
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 25,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EventsManager/EventManager.cpp");

    Singleton = this;
}

void GlobalEventManager::update(float time)
{
    UpdateEvents(static_cast<int>(time));
}
