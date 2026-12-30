#include "game/CBulletTime.h"
#include "game/MpManager.h"
#include "game/SlomoButton.h"

static CBulletTime *GetBulletTime()
{
    if (CBulletTime::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 16,
                    "../../src/Game/Gameplay/BulletTime.h");
    }
    return CBulletTime::Singleton;
}

static MpManager *GetMpManager()
{
    if (MpManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

SlomoButton::SlomoButton(int id)
    : m_bounds(), m_unk_190(1.0f)
{
    m_unk_4 = E_STATE_N1;
    m_unk_28 = "btn_jump";
    m_unk_50 = GetMpManager()->IsMultiplayerGame() ? "btn_jumpicon" : "slomo_icon";
    m_unk_78 = "slomo_anim_fill";
    m_unk_C8 = "slomo_filled";
    m_unk_F0 = "arrowsslomo";
    m_unk_118 = "hint_slomo";
    m_unk_140 = "hint_slomo_drag";
    m_unk_168 = "hint_arrows2";

    m_unk_28.GetPosition(m_unk_20, m_unk_24);
    m_unk_28.GetBounds(m_bounds);

    m_unk_8 = id;
    m_unk_4 = E_STATE_1;
    switch (id) {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        break;
    default:
        m_unk_4 = E_STATE_0;
        OnStateChange(E_STATE_1);
        break;
    }
    m_unk_C = 0;
}

void SlomoButton::Update()
{
    float prevCharge = m_unk_190;
    if (GetBulletTime() == 0) {
        return;
    }

    int currentCharge = GetBulletTime()->GetCurrentCharge();
    int maxCharge = GetBulletTime()->GetMaximumCharge();
    m_unk_190 = static_cast<float>(currentCharge) / static_cast<float>(maxCharge);
    m_unk_78.GotoFrame(static_cast<int>(m_unk_190 * 119.0f), false);

    if (m_unk_4 != E_STATE_4 && m_unk_4 != E_STATE_1) {
        if (prevCharge < 1.0f && m_unk_190 == 1.0f) {
            m_unk_C8.SetVisible(true);
            m_unk_C8.GotoFrame(0, true);
        } else if (!m_unk_C8.IsPlaying()) {
            m_unk_C8.SetVisible(false);
        }
    }

    if (m_unk_4 == E_STATE_5 && !m_unk_28.IsPlaying()) {
        SetState(E_STATE_0);
    }
}
