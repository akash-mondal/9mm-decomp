#include "game/CAnimationComponent.h"
#include "glitch/collada/STriggeredEvent.h"
#include "functions.h"
#include "globals.h"

void AnimationEventCallback(const glitch::collada::STriggeredEvent &triggeredEvent, void *data)
{
    if (data) {
        reinterpret_cast<CAnimationComponent *>(data)->HandleEvents(triggeredEvent.m_unk_4);
    }
}
