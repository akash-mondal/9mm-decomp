#include "game/CGameSettings.h"
#include "game/Application.h"

void CGameSettings::InitGamepad()
{
    if (Application::GetInstance()->m_unk_B0 != -1) {
        Application *application = Application::GetInstance();
        int slot = 0;

        for (; slot < 15; ++slot) {
            if (application->m_unk_B0 == m_unk_7C[slot])
                break;
        }

        if (slot == 15)
            slot = -1;

        m_unk_78 = slot;
    }
}
