#include "game/FlashManager.h"
#include "game/PickableNotifier.h"
int itoa(int, char *);

template <>
std::deque<std::pair<int, std::string> >::~deque() __attribute__((noinline));
template <>
std::_Deque_base<std::pair<int, std::string>,
                 std::allocator<std::pair<int, std::string> > >::_Deque_base(
    const std::allocator<std::pair<int, std::string> > &,
    std::size_t) __attribute__((noinline));
template <>
void std::deque<std::pair<int, std::string> >::push_back(
    const std::pair<int, std::string> &) __attribute__((noinline));


void PickableNotifier::Enable(bool enable)
{
    FlashManager::GetInstance()->SetVisible("ammo_anim1", enable, false);
    FlashManager::GetInstance()->SetVisible("ammo_anim2", enable, false);
    FlashManager::GetInstance()->SetVisible("ammo_anim3", enable, false);
}

int PickableNotifier::PickNotify(int item, int amount)
{
    char text[16] = "";
    if (amount)
        itoa(amount, text);
    m_unk_0.push_back(std::make_pair(item, std::string(text)));
    return 0;
}

#pragma clang optimize off
PickableNotifier::PickableNotifier()
    : m_unk_0(static_cast<const std::deque<std::pair<int, std::string> > &>(
          std::deque<std::pair<int, std::string> >()))
{
    FlashManager::GetInstance()->GotoFrame("ammo_anim1", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim2", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim3", 60, false);
}
#pragma clang optimize on

#pragma clang optimize off
PickableNotifier::~PickableNotifier()
{
}
#pragma clang optimize on
