// This file was compiled with an absolute path.
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "glitch/ps/PSConstants.h"
#include "game/SoundStateManager.h"
#include "game/VoxSoundManager.h"

enum MusicColumn { MUSIC_NAME, MUSIC_ACTION_STATE, MUSIC_CURRENT_STATE, MUSIC_COLUMN_COUNT };

std::string SOUNDS[][MUSIC_COLUMN_COUNT] = {
    { "m_police_station_radio1", "action", "inside_far" },
    { "m_police_station_radio1.2", "action", "inside_close" },
    { "m_club", "action", "inside" },
    { "m_club_movie_studio", "action", "" },
    { "m_urban_gym", "action", "" },
    { "m_mexico", "action", "idle" },
    { "m_latino_ghetto_radio2", "action", "" },
    { "m_family_reunion_action2", "action", "idle" },
    { "m_drug_lab", "action", "idle" },
    { "m_latino_ghetto_radio3", "action", "idle" },
    { "m_latino_ghetto_radio3_copy", "action", "idle" },
};

std::string SOUNDS_TO_TURN_OFF[] = { "m_urban_parking" };

static const int SOUND_COUNT = sizeof(SOUNDS) / sizeof(SOUNDS[0]);
static const int TURN_OFF_FADE_MS = 2500;

typedef std::vector<std::pair<std::string, std::string> > MusicStates;

SoundStateManager *SoundStateManager::m_instance = NULL;

SoundStateManager *SoundStateManager::GetInstance()
{
    if (!m_instance)
        m_instance = new SoundStateManager();
    return m_instance;
}

void SoundStateManager::Reset()
{
    m_unk_4.clear();
}

void SoundStateManager::EnableActionState(bool enable)
{
    m_unk_0 = enable;

    if (enable) {
        for (int i = 0; i < SOUND_COUNT; i++) {
            if (VoxSoundManager::GetInstance()->IsPlaying(SOUNDS[i][MUSIC_NAME].c_str()))
                VoxSoundManager::GetInstance()->SetInteractiveMusicState(SOUNDS[i][MUSIC_NAME].c_str(), SOUNDS[i][MUSIC_ACTION_STATE].c_str());
        }
    } else {
        for (int i = 0; i < SOUND_COUNT; i++) {
            if (VoxSoundManager::GetInstance()->IsPlaying(SOUNDS[i][MUSIC_NAME].c_str()) && !SOUNDS[i][MUSIC_CURRENT_STATE].empty())
                VoxSoundManager::GetInstance()->SetInteractiveMusicState(SOUNDS[i][MUSIC_NAME].c_str(), SOUNDS[i][MUSIC_CURRENT_STATE].c_str());
        }
        if (VoxSoundManager::GetInstance()->IsPlaying(SOUNDS_TO_TURN_OFF[0].c_str()))
            VoxSoundManager::GetInstance()->Stop(SOUNDS_TO_TURN_OFF[0].c_str(), TURN_OFF_FADE_MS);
    }
}

void SoundStateManager::OnInteractiveMusicStateChange(const std::string &sound, const std::string &state)
{
    for (int i = 0; i < SOUND_COUNT; i++) {
        if (sound == SOUNDS[i][MUSIC_NAME] && SOUNDS[i][MUSIC_ACTION_STATE].compare(state) != 0)
            SOUNDS[i][MUSIC_CURRENT_STATE] = state;
    }

    for (MusicStates::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it) {
        if (it->first == sound) {
            it->second = state;
            return;
        }
    }
    m_unk_4.push_back(std::make_pair(sound, state));
}

std::string SoundStateManager::GetInteractiveMusicState(const std::string &sound) const
{
    for (MusicStates::const_iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it) {
        if (it->first == sound)
            return it->second;
    }
    return "";
}
