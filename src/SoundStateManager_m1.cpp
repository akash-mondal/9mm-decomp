#include "game/SoundStateManager.h"
#include "game/VoxSoundManager.h"
#include <utility>

struct InteractiveMusicEntry {
    std::string soundName;
    std::string actionState;
    std::string restoreState;
};

extern InteractiveMusicEntry SOUNDS[11];
extern const char *SOUNDS_TO_TURN_OFF[7];

template <>
int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &) const;
template <>
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);

template <>
void std::vector<std::pair<std::string, std::string> >::push_back(
    const std::pair<std::string, std::string> &) __attribute__((noinline));

struct MusicStateCopy {
    std::string restoreState;
    std::string actionState;

    MusicStateCopy(const std::string &state, const std::string &sound)
        : restoreState(state), actionState(sound) {}
};

static inline VoxSoundManager *GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    return VoxSoundManager::Singleton;
}

void SoundStateManager::EnableActionState(bool enable)
{
    m_unk_0 = enable;

    if (enable) {
        for (int i = 0; i < 11; ++i) {
            const InteractiveMusicEntry &entry = SOUNDS[i];
            if (GetVoxSoundManager()->IsPlaying(entry.soundName.c_str())) {
                GetVoxSoundManager()->SetInteractiveMusicState(
                    entry.soundName.c_str(), entry.actionState.c_str());
            }
        }
        return;
    }

    for (int i = 0; i < 11; ++i) {
        const InteractiveMusicEntry &entry = SOUNDS[i];
        if (GetVoxSoundManager()->IsPlaying(entry.soundName.c_str())
            && !entry.restoreState.empty()) {
            GetVoxSoundManager()->SetInteractiveMusicState(
                entry.soundName.c_str(), entry.restoreState.c_str());
        }
    }

    if (GetVoxSoundManager()->IsPlaying(SOUNDS_TO_TURN_OFF[0]))
        GetVoxSoundManager()->Stop(SOUNDS_TO_TURN_OFF[0], 2500);
}

void SoundStateManager::OnInteractiveMusicStateChange(
    const std::string &sound, const std::string &state)
{
    for (int i = 0; i < 11; ++i) {
        InteractiveMusicEntry &entry = SOUNDS[i];
        if (sound.compare(entry.soundName) == 0 && entry.actionState.compare(state) != 0)
            entry.restoreState.assign(state);
    }

    for (std::vector<std::pair<std::string, std::string> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        if (it->first.compare(sound) == 0) {
            it->second.assign(state);
            return;
        }
    }

    MusicStateCopy copies(state, sound);
    std::pair<std::string, std::string> newEntry(copies.actionState, copies.restoreState);
    m_unk_4.push_back(newEntry);
}
