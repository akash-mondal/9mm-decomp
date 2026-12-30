// Which sound a step makes on each material
#include "glitch/ps/PSConstants.h"
#include <string>
#include <utility>

typedef std::pair<int, std::pair<std::string, std::string> > MaterialEvent; // material, the two sounds

static const MaterialEvent MATERIAL_FOOTSTEP_EVENTS[] = {
    std::make_pair(0, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
    std::make_pair(1, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
    std::make_pair(2, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
    std::make_pair(3, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
    std::make_pair(4, std::make_pair("env_fs_run_wet_floor", "env_fs_walk_wet_floor")),
    std::make_pair(5, std::make_pair("env_fs_run_concrete_int", "env_fs_walk_concrete_int")),
    std::make_pair(6, std::make_pair("env_fs_run_wood", "env_fs_walk_wood")),
    std::make_pair(7, std::make_pair("env_fs_run_wood_planks", "env_fs_walk_wood_planks")),
    std::make_pair(8, std::make_pair("env_fs_run_metal", "env_fs_walk_metal")),
    std::make_pair(9, std::make_pair("env_fs_run_gravel", "env_fs_walk_gravel")),
    std::make_pair(10, std::make_pair("env_fs_run_wet_floor", "env_fs_walk_wet_floor")),
    std::make_pair(12, std::make_pair("env_fs_run_grass", "env_fs_walk_grass")),
    std::make_pair(13, std::make_pair("env_fs_run_concrete_int", "env_fs_walk_concrete_int")),
    std::make_pair(14, std::make_pair("env_fs_run_wood_planks", "env_fs_walk_wood_planks")),
    std::make_pair(15, std::make_pair("env_fs_run_gravel", "env_fs_walk_gravel")),
    std::make_pair(16, std::make_pair("env_fs_run_sand", "env_fs_walk_sand")),
    std::make_pair(17, std::make_pair("env_fs_run_metal", "env_fs_walk_metal")),
    std::make_pair(18, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
    std::make_pair(19, std::make_pair("env_fs_run_concrete", "env_fs_walk_concrete")),
};

static const MaterialEvent MATERIAL_JUMP_EVENTS[] = {
    std::make_pair(0, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
    std::make_pair(1, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
    std::make_pair(2, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
    std::make_pair(3, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
    std::make_pair(4, std::make_pair("sfx_fs_jump_wet_floor", "sfx_body_roll_wet_floor")),
    std::make_pair(5, std::make_pair("sfx_fs_jump_concrete_int", "sfx_body_roll_concrete_int")),
    std::make_pair(6, std::make_pair("sfx_fs_jump_wood", "sfx_body_roll_wood")),
    std::make_pair(7, std::make_pair("sfx_fs_jump_wood_plank", "sfx_body_roll_wood_plank")),
    std::make_pair(8, std::make_pair("sfx_fs_jump_metal", "sfx_body_roll_metal")),
    std::make_pair(9, std::make_pair("sfx_fs_jump_gravel", "sfx_body_roll_gravel")),
    std::make_pair(10, std::make_pair("sfx_fs_jump_wet_floor", "sfx_body_roll_wet_floor")),
    std::make_pair(12, std::make_pair("sfx_fs_jump_grass", "sfx_body_roll_grass")),
    std::make_pair(13, std::make_pair("sfx_fs_jump_concrete_int", "sfx_body_roll_concrete_int")),
    std::make_pair(14, std::make_pair("sfx_fs_jump_wood_planks", "sfx_body_roll_wood_planks")),
    std::make_pair(15, std::make_pair("sfx_fs_jump_wet_gravel", "sfx_body_roll_wet_gravel")),
    std::make_pair(16, std::make_pair("sfx_fs_jump_sand", "sfx_body_roll_sand")),
    std::make_pair(17, std::make_pair("sfx_fs_jump_metal", "sfx_body_roll_metal")),
    std::make_pair(18, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
    std::make_pair(19, std::make_pair("sfx_fs_jump_concrete", "sfx_body_roll_concrete")),
};

const std::string &GetFootstepSoundEvent(int material, bool running)
{
    for (int i = 0; i != 19; ++i) {
        if (MATERIAL_FOOTSTEP_EVENTS[i].first == material)
            return running ? MATERIAL_FOOTSTEP_EVENTS[i].second.first : MATERIAL_FOOTSTEP_EVENTS[i].second.second;
    }
    return running ? MATERIAL_FOOTSTEP_EVENTS[0].second.first : MATERIAL_FOOTSTEP_EVENTS[0].second.second;
}
