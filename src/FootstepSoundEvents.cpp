#include "glitch/ps/PSConstants.h"
#include "game/MaterialEvents.h"



const std::string &GetFootstepSoundEvent(int material, bool running)
{
    for (int i = 0; i != 19; ++i) {
        if (MATERIAL_FOOTSTEP_EVENTS[i].first == material)
            return running ? MATERIAL_FOOTSTEP_EVENTS[i].second.first : MATERIAL_FOOTSTEP_EVENTS[i].second.second;
    }
    return running ? MATERIAL_FOOTSTEP_EVENTS[0].second.first : MATERIAL_FOOTSTEP_EVENTS[0].second.second;
}
