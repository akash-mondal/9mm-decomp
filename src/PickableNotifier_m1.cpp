#include "game/PickableNotifier.h"
#include "game/CBulletTime.h"
#include "game/FlashManager.h"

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

    return 0;
}
