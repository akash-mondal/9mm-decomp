#include "glitch/ps/PSConstants.h"
#include "game/FlashManager.h"
#include "game/PickableNotifier.h"
#include "game/CBulletTime.h"


int itoa(int, char *);

template <>
std::deque<std::pair<int, std::string> >::~deque() ;

template <>
std::_Deque_base<std::pair<int, std::string>,
                 std::allocator<std::pair<int, std::string> > >::_Deque_base(
    const std::allocator<std::pair<int, std::string> > &,
    std::size_t) ;

template <>
void std::deque<std::pair<int, std::string> >::push_back(
    const std::pair<int, std::string> &) ;

#pragma clang optimize off
#pragma clang optimize on
#pragma clang optimize off
#pragma clang optimize on

PickableNotifier::~PickableNotifier()
{
}

static inline const std::deque<std::pair<int, std::string> > &NotifierRef(const std::deque<std::pair<int, std::string> > &d)
{
    return d;
}

PickableNotifier::PickableNotifier()
    : m_unk_0(NotifierRef(std::deque<std::pair<int, std::string> >()))
{
    FlashManager::GetInstance()->GotoFrame("ammo_anim1", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim2", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim3", 60, false);
}

void PickableNotifier::PickNotify(int item, int amount)
{
    char text[16] = "";
    if (amount)
        itoa(amount, text);
    m_unk_0.push_back(std::make_pair(item, std::string(text)));
}

void PickableNotifier::Enable(bool enable)
{
    FlashManager::GetInstance()->SetVisible("ammo_anim1", enable, false);
    FlashManager::GetInstance()->SetVisible("ammo_anim2", enable, false);
    FlashManager::GetInstance()->SetVisible("ammo_anim3", enable, false);
}


namespace {

extern const char *pickable_anim[3];
extern const char *pickable_text[5];
extern const char *pickable_item[24];

}

int PickableNotifier::Update()
{
    char name[32];

    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    }

    int playTime = CBulletTime::Singleton->GetPlayTime();

    for (int index = 1; index < 4; ++index) {
        int timestamp = m_unk_28[index - 1];
        if (timestamp == 0 || playTime - timestamp >= 2000) {
            m_unk_28[index - 1] = 0;

            if (!m_unk_0.empty()) {
                m_unk_28[index - 1] = playTime;

                const char *animName = pickable_anim[index - 1];
                FlashManager::GetInstance()->GotoFrame(animName, "start", true);

                const char *text = m_unk_0.front().second.c_str();
                const char *textName = pickable_text[index - 1];
                FlashManager::GetInstance()->SetText(textName, text, true);

                int item = m_unk_0.front().first;
                sprintf(name, "%s%d", pickable_item[0], index);
                FlashManager::GetInstance()->SetVisible(name, item == 0, false);

                for (int itemIndex = 1; itemIndex < 24; ++itemIndex) {
                    sprintf(name, "%s%d", pickable_item[itemIndex], index);
                    FlashManager::GetInstance()->SetVisible(name, item == itemIndex, false);
                }

                m_unk_0.pop_front();
            }
        }
    }

}
