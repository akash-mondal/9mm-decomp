#include "game/FlashManager.h"
#include "game/PickableNotifier.h"
int itoa(int, char *);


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
    std::string str(text);
    m_unk_0.push_back(std::make_pair(item, str));
    return 0;
}

#pragma clang optimize off
PickableNotifier::PickableNotifier()
{
    FlashManager::GetInstance()->GotoFrame("ammo_anim1", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim2", 60, false);
    FlashManager::GetInstance()->GotoFrame("ammo_anim3", 60, false);
}
#pragma clang optimize on

PickableNotifier::~PickableNotifier()
{
}
