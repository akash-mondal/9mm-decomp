// Gameplay/Core/Components/NPCAnimationComponent.cpp
#include "game/NPCAnimationComponent.h"
#include "glitch/core/SSharedString.h"
#include "game/BlendController.h"
#include "game/CComponentNPCAnimated.h"
#include "game/CContainerAnimFile.h"
#include "game/CContainerFilterNode.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CSceneNodeAnimatorAdditive.h"
#include "glitch/collada/CSceneNodeAnimatorDelta.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ITimelineController.h"

static const char SOURCE_FILE[] = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/NPCAnimationComponent.cpp";

int random(int);

// the last blend nodes of the animation tree
enum {
    CustomAnim1Node = 15,
    CustomAnim2Node = 16,
    AnimStateNode = 17,
    ShootingNode = 18,
    HurtNode = 19,
    NODE_COUNT = 21
};

static const int FLAT_ANIMATORS = 5;

// the clips of the movement nodes for each kind of weapon and character
const char *MOVE_ANIM_NAMES[13][76] = {
    {
        "mc_pistol_idle_all",
        "mc_pistol_aim_up_idle",
        "gang_pistol_aim_idle",
        "mc_pistol_aim_down_idle",
        "mc_pistol_run_left",
        "mc_pistol_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_pistol_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "gang_pistol_aim_back_run_l",
        "gang_pistol_aim_back_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l",
        "gang_pistol_aim_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l",
        "gang_pistol_aim_back_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_run_left_aim_strgt",
        "mc_pistol_run_right_aim_strgt",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "mc_pistol_aim_run",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "gang_pistol_idle",
        "gang_pistol_aim_up_idle",
        "gang_pistol_aim_idle",
        "gang_pistol_aim_down_idle",
        "mc_pistol_run_left",
        "mc_pistol_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_pistol_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_run_left_aim_strgt",
        "mc_pistol_run_right_aim_strgt",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "mc_pistol_aim_run",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "gang_mp5_idle_all",
        "mc_mp5_aim_up_idle",
        "mc_mp5_aim_idle",
        "mc_mp5_aim_down_idle",
        "mc_mp5_run_left",
        "mc_mp5_run_right",
        "mc_mp5_run_left_backwards",
        "mc_mp5_run_right_backwards",
        "mc_mp5_run",
        "mc_mp5_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "gang_mp5_aim_back_run_l",
        "gang_mp5_aim_back_run_r",
        "gang_mp5_run_left_bkwds_aim_strgt",
        "gang_mp5_run_right_bkwds_aim_strgt",
        "gang_mp5_aim_front_run_forward_l",
        "gang_mp5_aim_run_backwards",
        "gang_mp5_aim_run_l",
        "gang_mp5_aim_run_r",
        "gang_mp5_run_left_bkwds_aim_strgt",
        "gang_mp5_run_right_bkwds_aim_strgt",
        "gang_mp5_aim_front_run_forward",
        "gang_mp5_aim_run_backwards",
        "gang_mp5_aim_back_run_l",
        "gang_mp5_aim_back_run_r",
        "gang_mp5_run_left_bkwds_aim_strgt",
        "gang_mp5_run_right_bkwds_aim_strgt",
        "gang_mp5_aim_front_run_forward_r",
        "gang_mp5_aim_run_backwards",
        "mc_mp5_run_left_aim_strgt",
        "mc_mp5_run_right_aim_strgt",
        "mc_mp5_run_left_bkwds_aim_strgt",
        "mc_mp5_run_right_bkwds_aim_strgt",
        "mc_mp5_aim_run",
        "mc_mp5_aim_run_backwards",
        "gang_mp5_walking_aim_left",
        "gang_mp5_walking_aim_right",
        "gang_mp5_walking_aim_left_backwards",
        "gang_mp5_walking_aim_right_backwards",
        "gang_mp5_walking_aim",
        "gang_mp5_walking_aim_backwards",
        "gang_mp5_walking_aim_left",
        "gang_mp5_walking_aim_right",
        "gang_mp5_walking_aim_left_backwards",
        "gang_mp5_walking_aim_right_backwards",
        "gang_mp5_walking_aim",
        "gang_mp5_walking_aim_backwards",
        "gang_mp5_walking_aim_left",
        "gang_mp5_walking_aim_right",
        "gang_mp5_walking_aim_left_backwards",
        "gang_mp5_walking_aim_right_backwards",
        "gang_mp5_walking_aim",
        "gang_mp5_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "mc_pistol_idle_all",
        "mc_pistol_aim_up_idle",
        "gang_pistol_aim_idle",
        "mc_pistol_aim_down_idle",
        "mc_pistol_run_left",
        "mc_pistol_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_pistol_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_run_left_aim_strgt",
        "mc_pistol_run_right_aim_strgt",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "mc_pistol_aim_run",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "gang_remington_idle_all",
        "mc_pistol_aim_up_idle",
        "gang_remington_aim_idle",
        "mc_pistol_aim_down_idle",
        "mc_remington_run_left",
        "mc_remington_run_right",
        "mc_remington_run_left_backwards",
        "mc_remington_run_right_backwards",
        "mc_remington_run",
        "mc_remington_run_backwards",
        "gang_remington_run_left_aim_strgt",
        "gang_remington_run_right_aim_strgt",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_run",
        "gang_remington_aim_run_backwards",
        "gang_remington_aim_back_run_l",
        "gang_remington_aim_back_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward_l",
        "gang_remington_aim_run_backwards",
        "gang_remington_aim_run_l",
        "gang_remington_aim_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward",
        "gang_remington_aim_run_backwards",
        "gang_remington_aim_back_run_l",
        "gang_remington_aim_back_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward_r",
        "gang_remington_aim_run_backwards",
        "mc_remington_run_left_aim_strgt",
        "mc_remington_run_right_aim_strgt",
        "mc_remington_run_left_bkwds_aim_strgt",
        "mc_remington_run_right_bkwds_aim_strgt",
        "mc_remington_aim_run",
        "mc_remington_aim_run_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "gang_pistol_idle",
        "gang_pistol_idle",
        "gang_pistol_idle",
        "gang_pistol_idle",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "run_fast",
        "mc_pistol_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "run_fast",
        "mc_pistol_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "run_fast",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "run_fast",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "run_fast",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "run_fast",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "run_fast",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "run_fast",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "run_fast",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "run_fast",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "dog_idle",
        "dog_idle",
        "dog_idle",
        "dog_idle",
        "mc_pistol_run_left",
        "mc_pistol_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "dog_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "dog_run",
        "mc_pistol_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "dog_run",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "dog_run",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "dog_run",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_run_left_aim_strgt",
        "mc_pistol_run_right_aim_strgt",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "dog_run",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "dog_run",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "dog_run",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "dog_run",
        "gang_pistol_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "dog_run",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "mc_m4a1_idle_all",
        "mc_m4a1_aim_up_idle",
        "mc_m4a1_aim_idle",
        "mc_m4a1_aim_down_idle",
        "mc_m4a1_run_left",
        "mc_m4a1_run_right",
        "mc_m4a1_run_left_backwards",
        "mc_m4a1_run_right_backwards",
        "mc_m4a1_run",
        "mc_m4a1_run_backwards",
        "mc_m4a1_run_left_aim_strgt",
        "mc_m4a1_run_right_aim_strgt",
        "mc_m4a1_run_left_bkwds_aim_strgt",
        "mc_m4a1_run_right_bkwds_aim_strgt",
        "mc_m4a1_aim_run",
        "mc_m4a1_aim_run_backwards",
        "gang_remington_aim_back_run_l",
        "gang_remington_aim_back_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward_l",
        "gang_remington_aim_run_backwards",
        "gang_remington_aim_run_l",
        "gang_remington_aim_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward",
        "gang_remington_aim_run_backwards",
        "gang_remington_aim_back_run_l",
        "gang_remington_aim_back_run_r",
        "gang_remington_run_left_bkwds_aim_strgt",
        "gang_remington_run_right_bkwds_aim_strgt",
        "gang_remington_aim_front_run_forward_r",
        "gang_remington_aim_run_backwards",
        "mc_m4a1_run_left_aim_strgt",
        "mc_m4a1_run_right_aim_strgt",
        "mc_m4a1_run_left_bkwds_aim_strgt",
        "mc_m4a1_run_right_bkwds_aim_strgt",
        "mc_m4a1_aim_run",
        "mc_m4a1_aim_run_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "gang_remington_walking_aim_left",
        "gang_remington_walking_aim_right",
        "gang_remington_walking_aim_left_backwards",
        "gang_remington_walking_aim_right_backwards",
        "gang_remington_walking_aim",
        "gang_remington_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "jump_lft_roll_m4a1",
        "jump_rht_roll_m4a1",
        "jump_fwd_roll_m4a1",
        "jump_bck_roll_m4a1",
    },
    {
        "k_family_kneel_idle",
        "k_family_kneel_idle",
        "k_family_kneel_idle",
        "k_family_kneel_idle",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_run_l",
        "gang_pistol_run_r",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "k_family_run_forward",
        "k_family_run_bcwrds",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "gang_pistol_idle",
        "mc_pistol_aim_up_idle",
        "gang_pistol_aim_idle",
        "mc_pistol_aim_down_idle",
        "mc_pistol_run_left",
        "mc_pistol_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_pistol_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_run_left_aim_strgt",
        "mc_pistol_run_right_aim_strgt",
        "mc_pistol_run_left_bkwds_aim_strgt",
        "mc_pistol_run_right_bkwds_aim_strgt",
        "mc_pistol_aim_run",
        "mc_pistol_aim_run_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "gang_pistol_walking_aim_left",
        "gang_pistol_walking_aim_right",
        "gang_pistol_walking_aim_left_backwards",
        "gang_pistol_walking_aim_right_backwards",
        "gang_pistol_walking_aim",
        "gang_pistol_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "sec_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
    {
        "mc_pistol_akimbo_idle_all",
        "mc_pistol_akimbo_aim_up_idle",
        "mc_pistol_akimbo_aim_idle",
        "mc_pistol_akimbo_aim_down_idle",
        "mc_pistol_akimbo_run_left",
        "mc_pistol_akimbo_run_right",
        "mc_pistol_akimbo_run_left_backwards",
        "mc_pistol_akimbo_run_right_backwards",
        "mc_pistol_akimbo_run",
        "mc_pistol_akimbo_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_akimbo_run_left_backwards",
        "mc_pistol_akimbo_run_right_backwards",
        "mc_sprint",
        "mc_pistol_akimbo_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_akimbo_run_left_aim_strgt",
        "mc_pistol_akimbo_run_right_aim_strgt",
        "mc_pistol_akimbo_run_left_bkwds_aim_strgt",
        "mc_pistol_akimbo_run_right_bkwds_aim_strgt",
        "mc_pistol_akimbo_aim_run",
        "mc_pistol_akimbo_aim_run_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "jump_pistol_akimbo_lft_roll",
        "jump_pistol_akimbo_rht_roll",
        "jump_pistol_akimbo_fwd_roll",
        "jump_pistol_akimbo_bck_roll",
    },
    {
        "mc_pistol_akimbo_idle_all",
        "mc_pistol_akimbo_aim_up_idle",
        "mc_pistol_akimbo_aim_idle",
        "mc_pistol_akimbo_aim_down_idle",
        "mc_pistol_akimbo_run_left",
        "mc_pistol_akimbo_run_right",
        "mc_pistol_akimbo_run_left_backwards",
        "mc_pistol_akimbo_run_right_backwards",
        "mc_pistol_akimbo_run",
        "mc_pistol_akimbo_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_akimbo_run_left_backwards",
        "mc_pistol_akimbo_run_right_backwards",
        "mc_sprint",
        "mc_pistol_akimbo_run_backwards",
        "gang_pistol_aim_front_run_l1",
        "gang_pistol_aim_back_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_l",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_run_l1",
        "gang_pistol_aim_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward",
        "gang_pistol_aim_run_backwards",
        "gang_pistol_aim_back_run_l1",
        "gang_pistol_aim_front_run_r1",
        "gang_pistol_run_left_bkwds_aim_strgt",
        "gang_pistol_run_right_bkwds_aim_strgt",
        "gang_pistol_aim_front_run_forward_r",
        "gang_pistol_aim_run_backwards",
        "mc_pistol_akimbo_run_left_aim_strgt",
        "mc_pistol_akimbo_run_right_aim_strgt",
        "mc_pistol_akimbo_run_left_bkwds_aim_strgt",
        "mc_pistol_akimbo_run_right_bkwds_aim_strgt",
        "mc_pistol_akimbo_aim_run",
        "mc_pistol_akimbo_aim_run_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "gang_pistol_akimbo_walking_aim_left",
        "gang_pistol_akimbo_walking_aim_right",
        "gang_pistol_akimbo_walking_aim_left_backwards",
        "gang_pistol_akimbo_walking_aim_right_backwards",
        "gang_pistol_akimbo_walking_aim",
        "gang_pistol_akimbo_walking_aim_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "jump_pistol_akimbo_lft_roll",
        "jump_pistol_akimbo_rht_roll",
        "jump_pistol_akimbo_fwd_roll",
        "jump_pistol_akimbo_bck_roll",
    },
    {
        "mc_money_bag_idle",
        "mc_money_bag_idle",
        "mc_money_bag_idle",
        "mc_money_bag_idle",
        "mc_noweapon_run_left",
        "mc_noweapon_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_noweapon_run",
        "mc_pistol_run_backwards",
        "mc_sprint_left",
        "mc_sprint_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_sprint",
        "mc_pistol_run_backwards",
        "mc_noweapon_run_left",
        "mc_noweapon_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_noweapon_run",
        "mc_pistol_run_backwards",
        "mc_noweapon_run_left",
        "mc_noweapon_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_noweapon_run",
        "mc_pistol_run_backwards",
        "mc_noweapon_run_left",
        "mc_noweapon_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_noweapon_run",
        "mc_pistol_run_backwards",
        "mc_noweapon_run_left",
        "mc_noweapon_run_right",
        "mc_pistol_run_left_backwards",
        "mc_pistol_run_right_backwards",
        "mc_noweapon_run",
        "mc_pistol_run_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "mc_noweapon_walk_left",
        "mc_noweapon_walk_right",
        "mc_noweapon_walk_left_backwards",
        "mc_noweapon_walk_right_backwards",
        "mc_noweapon_walk",
        "mc_noweapon_walk_backwards",
        "gang_pistol_jump_lft_roll",
        "gang_pistol_jump_rht_roll",
        "gang_pistol_jump_fwd_roll",
        "gang_pistol_jump_bck_roll",
    },
};

const char *NPC_SHOOT_ANIM_NAMES[] = { // 39 of 39
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_mp5_aim_shoot",
    "mc_mp5_aim_shoot",
    "mc_mp5_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_remington_aim_shoot",
    "mc_remington_aim_shoot",
    "mc_remington_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_m4a1_aim_shoot",
    "mc_m4a1_aim_shoot",
    "mc_m4a1_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_pistol_aim_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_aim_reload",
    "mc_pistol_akimbo_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_akimbo_aim_reload",
    "mc_pistol_akimbo_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_akimbo_aim_reload",
    "mc_pistol_akimbo_shoot",
    "mc_pistol_kneel_shoot",
    "mc_pistol_akimbo_aim_reload",
};

const char *NPC_IDLE_STANDING_ANIM_NAMES[] = { // 2 of 9
    "sec_idle_hands_crossed",
    "gang_pistol_idle",
};

const char *NPC_HURT_ANIM_NAMES[16][2] = {
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_mp5_hurt", "mc_mp5_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_remington_hurt", "mc_remington_hurt2" },
    { "mc_m4a1_hurt", "mc_m4a1_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
    { "mc_pistol_hurt", "mc_pistol_hurt2" },
};

DEFINED_IN_HEADER(CComponentNPCAnimated::~CComponentNPCAnimated() {})

void CComponentNPCAnimated::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerAnimFile());
        stream->ReadString(m_unk_4.back().m_unk_0);
    }
}

void NPCAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentNPCAnimated = new CComponentNPCAnimated();
        m_componentNPCAnimated->Load(stream);
    } else {
        m_componentNPCAnimated =
            static_cast<CComponentNPCAnimated *>(IComponent::m_unk_8);
    }

    if (!m_componentNPCAnimated) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x389,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/NPCAnimationComponent.cpp");
    }

    ConstructAnimators();
}

void NPCAnimationComponent::ConstructAnimators()
{
    if (!IComponent::m_gameObject)
        printf("assert %s failed(%d) %s\n", "m_pObject", 471, SOURCE_FILE);
    m_unk_10 = IComponent::m_gameObject->GetSceneNode();
    if (!m_unk_10)
        printf("assert %s failed(%d) %s\n", "m_animatedNode", 474, SOURCE_FILE);
    m_unk_10->removeAnimators();

    m_animationSet = new glitch::collada::CAnimationSet;
    for (int i = 0; i < m_componentNPCAnimated->m_unk_4.size(); ++i) {
        const glitch::core::stringc &fileName = m_componentNPCAnimated->m_unk_4[i].m_unk_0;
        if (fileName.size()) {
            glitch::collada::CColladaDatabase database(fileName.c_str(), &glitch::collada::CColladaDatabase::DefaultFactory);
            m_animationSet->addAnimationLibrary(database);
        }
    }
    m_animationSet->compile();

    ConstructFilters();

    m_unk_34.resize(1);
    m_unk_1C.resize(73);
    m_unk_28.resize(NODE_COUNT);
    m_unk_7C.resize(NODE_COUNT);

    for (int i = 0; i < m_unk_1C.size(); ++i) {
        m_unk_1C[i] = new CustomSceneNodeAnimatorSet(m_animationSet);
        m_unk_1C[i]->getTimelineCtrl()->setEndCallback(StateAnimFinishedCallback, this);
        m_unk_1C[i]->setEventCallback(AnimationEventCallback, this);
    }
    for (int i = 0; i < m_unk_28.size(); ++i)
        m_unk_28[i] = new CustomSceneNodeAnimatorBlender;
    for (int i = 0; i < m_unk_34.size(); ++i)
        m_unk_34[i] = new CustomSceneNodeAnimatorMixer;
    for (int i = 0; i < m_unk_40.size(); ++i)
        m_unk_40[i] = new glitch::collada::CSceneNodeAnimatorAdditive;
    for (int i = 0; i < m_unk_4C.size(); ++i)
        m_unk_4C[i] = new glitch::collada::CSceneNodeAnimatorDelta(m_animationSet);
    for (int i = 0; i < m_unk_7C.size(); ++i)
        m_unk_7C[i] = new BlendController;

    SetMotionNode("Bip01-node");
    SetRotationNode("Bip01-node");
    if (!m_unk_13C) {
        SetMotionNode("Bip001-node");
        SetRotationNode("Bip001-node");
        for (int i = 0; i < m_unk_1C.size(); ++i) {
            m_unk_1C[i]->setMotionNode("Bip001-node");
            m_unk_1C[i]->setRotationNode("Bip001-node");
        }
    } else {
        for (int i = 0; i < m_unk_1C.size(); ++i) {
            m_unk_1C[i]->setMotionNode("Bip01-node");
            m_unk_1C[i]->setRotationNode("Bip01-node");
        }
    }

    m_unk_1A8 = 0;
    m_unk_1AC = 0;
    m_unk_174 = 0;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 300);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 200);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 14;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 100);
    }
    ++m_unk_1A8;

    m_unk_174 = m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_18C = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC++]->getTimelineCtrl()->setEndCallback(CustomAnim1FinishedCallback, this);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_190 = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC++]->getTimelineCtrl()->setEndCallback(CustomAnim2FinishedCallback, this);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    if (m_unk_1A8 != AnimStateNode)
        printf("assert %s failed(%d) %s\n", "blend == NPCAnimationComponent::AnimStateNode", 794, SOURCE_FILE);
    m_unk_14C = AnimStateNode;
    for (int i = 0; i < AnimStateNode; ++i)
        m_unk_28[m_unk_1A8]->addAnimator(m_unk_28[i]);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    for (int i = 0; i < AnimStateNode; ++i) {
        m_unk_7C[i]->m_blendController = m_unk_7C[m_unk_1A8];
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 50);
    }
    ++m_unk_1A8;

    for (int i = 0; i < m_unk_1AC; ++i)
        m_unk_1C[i]->removeBuffers();

    m_customSceneNodeAnimatorBlender = new CustomSceneNodeAnimatorBlender;
    m_unk_5C.resize(FLAT_ANIMATORS);
    m_unk_68.resize(FLAT_ANIMATORS);
    for (int i = 0; i < m_unk_5C.size(); ++i) {
        m_unk_5C[i] = new CustomSceneNodeAnimatorSet(m_animationSet);
        m_unk_5C[i]->getTimelineCtrl()->setEndCallback(StateAnimFinishedCallback, this);
        m_unk_5C[i]->setEventCallback(AnimationEventCallback, this);
        m_customSceneNodeAnimatorBlender->addAnimator(m_unk_5C[i]);
    }
    m_customSceneNodeAnimatorBlender->compile(NULL);

    if (m_unk_1A8 != ShootingNode)
        printf("assert %s failed(%d) %s\n", "blend == NPCAnimationComponent::ShootingNode", 829, SOURCE_FILE);
    m_unk_28[m_unk_1A8]->addAnimator(m_customSceneNodeAnimatorBlender);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_28[m_unk_1A8]->compile(NULL);
    m_unk_28[m_unk_1A8]->setAdditiveAnimator(true);
    m_unk_1C[m_unk_1AC]->setDeltaAnimator(true);
    m_unk_1C[m_unk_1AC]->getTimelineCtrl()->setEndCallback(ShootAnimFinishedCallback, this);
    m_unk_78 = m_unk_1C[m_unk_1AC];
    ++m_unk_1AC;
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1A8;

    if (m_unk_1A8 != HurtNode)
        printf("assert %s failed(%d) %s\n", "blend == NPCAnimationComponent::HurtNode", 847, SOURCE_FILE);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_7C[ShootingNode]->getRootAnimator());
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_28[m_unk_1A8]->compile(NULL);
    m_unk_28[m_unk_1A8]->setAdditiveAnimator(true);
    m_unk_1C[m_unk_1AC]->setDeltaAnimator(true);
    ++m_unk_1AC;
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1A8;

    m_unk_34[0]->addAnimator(m_unk_28[HurtNode]);
    m_unk_34[0]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_34[0]->compile(NULL);
    m_unk_74 = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC]->getTimelineCtrl()->setEndCallback(TorsoAnimFinishedCallback, this);
    m_unk_34[0]->AddFilter(1, m_unk_88);
    m_unk_1C[m_unk_1AC]->CompileFilter(m_unk_88, m_unk_1C[m_unk_1AC]);
    m_unk_7C[m_unk_1A8]->init(m_unk_34[0], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1AC;
    ++m_unk_1A8;

    m_customSceneNodeAnimatorMixer = m_unk_34[0];
    m_customSceneNodeAnimatorMixer->onBind(m_unk_10);
    m_unk_178 = m_unk_10->getSceneNodeFromUID("Bip01_Head-node");
    StateAnimStop(0);
    StateAnimStart(0, 1.0f, 0);
    updateAnimationTree(100);
}

NPCAnimationComponent::NPCAnimationComponent(CGameObject *gameObject)
    : PlayerAnimationComponent(gameObject)
{
}

void NPCAnimationComponent::PlayAnimation(const char *animationName,
                                          int animationSet, bool loop)
{
    int animationId = m_unk_18C->getAnimationId(animationName);
    if (animationId >= 0)
        PlayAnimation(animationId, animationSet, loop, 1.0f);
}

void NPCAnimationComponent::GetMotionVector(int animationId,
                                             glitch::core::vector3df &motion)
{
    if (m_unk_18C && m_unk_13C && m_unk_140 >= 0) {
        int clipStart = m_unk_18C->getClipStart(animationId);
        int clipEnd = m_unk_18C->getClipEnd(animationId);
        glitch::core::vector3df start(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df end(0.0f, 0.0f, 0.0f);

        m_unk_18C->getAnimationValue(m_unk_140, clipStart, &start);
        m_unk_18C->getAnimationValue(m_unk_140, clipEnd, &end);
        motion = end - start;
        return;
    }

    motion = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
}

void NPCAnimationComponent::SaveSave(CMemoryStream *stream)
{
    for (int i = 0; i < m_unk_1A8; ++i)
        m_unk_7C[i]->SerializeWeights(stream);

    for (int i = 0; i < m_unk_1AC; ++i) {
        stream->Write(m_unk_1C[i]->m_unk_E0);
        stream->Write(m_unk_1C[i]->getTimelineCtrl()->getLoop());
        stream->Write(m_unk_1C[i]->getTimelineCtrl()->getScale());
        stream->Write(m_unk_1C[i]->m_motionParam);
    }
}

void NPCAnimationComponent::SetMoveAnimations(int animationSet)
{
    for (int i = 0; i < m_unk_174; ++i) {
        // the last five clips are single jumps and rolls
        if (animationSet == 9) {
            for (int j = 0; j < static_cast<int>(m_unk_28[13]->m_unk_28.size()); ++j)
                m_unk_7C[13]->setTransition(j, 850);
            m_unk_1C[i]->setAnimation(MOVE_ANIM_NAMES[animationSet][i], i <= m_unk_174 - 5, 1.0f);
        } else {
            m_unk_1C[i]->setAnimation(MOVE_ANIM_NAMES[animationSet][i], i <= m_unk_174 - 5, 1.0f);
        }
    }

    m_unk_1A0 = animationSet;
}

void NPCAnimationComponent::SaveLoad(CMemoryStream *stream)
{
    for (int i = 0; i < m_unk_1A8; ++i)
        m_unk_7C[i]->DeserializeWeights(stream);

    for (int i = 0; i < m_unk_1AC; ++i) {
        int animationId;
        bool loop;
        float speed;
        int unusedAnimationId;

        stream->Read(animationId);
        stream->Read(loop);
        stream->Read(speed);
        m_unk_1C[i]->setAnimation(animationId, loop, speed);
        stream->Read(unusedAnimationId);
        if (animationId >= 0)
            m_unk_1C[i]->setAnimation(animationId, loop, speed);
    }
}

void NPCAnimationComponent::ShootAnimStart(const char *animationName, bool loop,
                                           float speed, float weight)
{
    CustomSceneNodeAnimatorSet *animator = static_cast<CustomSceneNodeAnimatorSet *>(
        m_unk_7C[18]->getSetAnimator(1));
    animator->setAnimation(animationName, loop, speed);
    m_unk_7C[18]->setWeight(1, weight);
}

void NPCAnimationComponent::ShootAnimStop()
{
    m_unk_7C[18]->setWeight(1, 0.0f);
}

void NPCAnimationComponent::SetMoveIntensities(float *forward, float *backward,
                                               float *left, float *right,
                                               float *forwardLeft,
                                               float *forwardRight)
{
    int moveAnimations[] = { 4, 9, 6, 7, 8, 13, 10, 11, 12, 5 };
    for (int i = 0; i < 10; ++i) {
        int animation = moveAnimations[i];
        m_unk_7C[animation]->setWeight(0, forward);
        m_unk_7C[animation]->setWeight(1, backward);
        m_unk_7C[animation]->setWeight(2, left);
        m_unk_7C[animation]->setWeight(3, right);
        m_unk_7C[animation]->setWeight(4, forwardLeft);
        m_unk_7C[animation]->setWeight(5, forwardRight);
    }
}

void NPCAnimationComponent::SetMoveSpeed(float speed)
{
    int moveAnimations[] = { 4, 9, 6, 7, 8, 5 };
    for (int i = 0; i < 6; ++i)
        m_unk_7C[moveAnimations[i]]->setSpeed(speed);
}

bool NPCAnimationComponent::ShootAnimRunning()
{
    return m_unk_7C[18]->getWeight(1) > 0.0f;
}

void NPCAnimationComponent::StartHurtAnim(int hurtIndex)
{
    int choice = random(2);
    const char *animationName = NPC_HURT_ANIM_NAMES[hurtIndex][choice];

    CustomSceneNodeAnimatorSet *animator = static_cast<CustomSceneNodeAnimatorSet *>(
        m_unk_7C[19]->getSetAnimator(1));
    animator->setAnimation(animationName, false, 1.0f);
    m_unk_7C[19]->setWeight(1, 1.0f);
}

void NPCAnimationComponent::SetCurrentAnimationSpeed(float speed)
{
    m_unk_7C[m_unk_194 == 0 ? 15 : 16]->setSpeed(speed);
}

NPCAnimationComponent::~NPCAnimationComponent()
{
}

int NPCAnimationComponent::GetAnimnationIdFromName(const char *animationName)
{
    return m_unk_18C->getAnimationId(animationName);
}

void NPCAnimationComponent::ResetComponent()
{
    if (IComponent::m_gameObject->m_unk_EC) {
        StateAnimStop(0);
        StateAnimStart(0, 1.0f, 0);
        updateAnimationTree(100);
    }
}

void NPCAnimationComponent::EnableCurrentAnimationMotionUpdate(bool enabled,
                                                               int motionParam)
{
    if (enabled) {
        m_unk_18C->setMotionParam(motionParam);
        m_unk_190->setMotionParam(motionParam);
    } else {
        m_unk_18C->setMotionParam(0);
        m_unk_190->setMotionParam(0);
    }
}

void NPCAnimationComponent::Update(int deltaTime)
{
    ++CLevel::s_iDebugInfoActiveEnemies;

    if (IComponent::m_gameObject->IsDead() && IsCurrentAnimFinished())
        return;

    PlayerAnimationComponent::Update(deltaTime);
}

void NPCAnimationComponent::CustomAnim1FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop()) {
        NPCAnimationComponent *component =
            static_cast<NPCAnimationComponent *>(userData);
        component->m_unk_198 = true;
        component->CustomAnimStop(0, 400);
    }
}

void NPCAnimationComponent::CustomAnim2FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop()) {
        NPCAnimationComponent *component =
            static_cast<NPCAnimationComponent *>(userData);
        component->m_unk_199 = true;
        component->CustomAnimStop(1, 400);
    }
}

void NPCAnimationComponent::CustomAnimStop(int which, int duration)
{
    int index = which ? 16 : 15;
    m_unk_7C[17]->setWeight(index, 0.0f);
    m_unk_7C[17]->setTransition(index, duration);
}

void NPCAnimationComponent::PlayAnimation(int animation, int clipIndex,
                                           bool loop, float speed)
{
    ++m_unk_194;
    m_unk_194 = m_unk_194 == 2 ? 0 : m_unk_194;

    m_unk_19C = animation;
    if (m_unk_194 == 0) {
        m_unk_18C->setAnimation(animation, loop, speed);
        m_unk_198 = false;
    } else {
        m_unk_199 = false;
        m_unk_190->setAnimation(animation, loop, speed);
    }

    StateAnimStop(clipIndex);
    StateAnimStart(m_unk_194 ? 16 : 15, 1.0f, clipIndex);
}

void NPCAnimationComponent::StateAnimStart(int index, float weight,
                                            int duration)
{
    m_unk_7C[17]->setWeight(index, weight);
    m_unk_7C[17]->setTransition(index, duration);
}

void NPCAnimationComponent::StateAnimStop(int duration)
{
    for (int i = 0; i < AnimStateNode; ++i) {
        m_unk_7C[17]->setWeight(i, 0.0f);
        m_unk_7C[17]->setTransition(i, duration);
    }
}

bool NPCAnimationComponent::IsCurrentAnimFinished()
{
    if (m_unk_194 == 0)
        return m_unk_198 || m_unk_7C[17]->getWeight(15) < 0.1f;
    return m_unk_199 || m_unk_7C[17]->getWeight(16) < 0.1f;
}

void NPCAnimationComponent::SetCurrentAnimationLoop(bool loop)
{
    if (m_unk_194 == 0)
        m_unk_18C->setAnimation(m_unk_19C, loop, 1.0f);
    else
        m_unk_190->setAnimation(m_unk_19C, loop, 1.0f);
}

const char *NPCAnimationComponent::GetRightJumpAnim()
{
    return MOVE_ANIM_NAMES[m_unk_1A0][65];
}

const char *NPCAnimationComponent::GetLeftJumpAnim()
{
    return MOVE_ANIM_NAMES[m_unk_1A0][64];
}

int NPCAnimationComponent::GetType() const
{
    return 13;
}

int NPCAnimationComponent::GetCurrentAnimationLength()
{
    if (m_unk_194 == 0)
        return m_unk_18C->getTimelineCtrl()->getCurrentClipLength();
    return m_unk_190->getTimelineCtrl()->getCurrentClipLength();
}
