#include "glitch/ps/PSConstants.h"
#include "game/SlomoButton.h"
#include "game/CBulletTime.h"
#include "game/MpManager.h"
#include "glitch/core/irrMath.h"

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

glitch::core::position2d<int> SlomoButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_28.GetPosition(pos.X, pos.Y);
    return pos;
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

void SlomoButton::OnStateChange(FlashEventableObject::eState)
{
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        m_unk_4 = E_STATE_4;
        Hide();
        return;
    }

    switch (m_unk_4) {
    case E_STATE_0:
        Show();
        m_unk_28.GotoFrame("activated", true);
        m_unk_50.GotoFrame("activated", true);
        break;
    case E_STATE_1:
    case E_STATE_4:
        Hide();
        return;
    case E_STATE_2:
        m_unk_28.GotoFrame("pressed", true);
        m_unk_50.GotoFrame("pressed", true);
        break;
    case E_STATE_3:
        m_unk_28.GotoFrame("released", true);
        m_unk_50.GotoFrame("released", true);
        SetState(E_STATE_5);
        return;
    }
}

SlomoButton::~SlomoButton()
{
}

void SlomoButton::Show()
{
    m_unk_28.SetVisible(true);
    m_unk_50.SetVisible(true);
    m_unk_78.SetVisible(true);
    m_unk_F0.SetVisible(true);
}

void SlomoButton::Hide()
{
    m_unk_28.SetVisible(false);
    m_unk_50.SetVisible(false);
    m_unk_78.SetVisible(false);
    m_unk_F0.SetVisible(false);
}

void SlomoButton::Drag(int x, int y)
{
    int startY;
    int startX;
    startX = m_unk_20;
    startY = m_unk_24;
    int distance = (int)__builtin_sqrt((double)x * (double)x + (double)(y * y));
    const int maxStep = 25;
    int step = maxStep;
    if (distance <= maxStep)
        step = distance;

    float slope;
    int moveX;
    if (y != 0)
        slope = (float)glitch::core::abs_(x) / (float)glitch::core::abs_(y);
    if (y == 0 || slope == glitch::core::ROUNDING_ERROR_32) {
        moveX = x > 0 ? step : -step;
    } else {
        float radius = __builtin_sqrtf((float)(step * step) / (slope * slope + 1.0f));
        float adjustedY = radius;
        if (y <= 0)
            adjustedY = -radius;
        moveX = x >= 1 ? (int)(slope * radius) : -(int)(slope * radius);
        startY += (int)adjustedY;
    }

    m_unk_50.SetPosition(moveX + startX, startY);
}

void SlomoButton::SetPos(int x, int y)
{
    m_unk_28.SetPosition(x, y);
    m_unk_50.SetPosition(x, y);
    m_unk_78.SetPosition(x, y);
    m_unk_C8.SetPosition(x, y);
    m_unk_F0.SetPosition(x, y);
    m_unk_118.SetPosition(x, y);
    m_unk_140.SetPosition(x, y);
    m_unk_168.SetPosition(x, y);
}

void SlomoButton::ResetDrag()
{
    m_unk_50.SetPosition(m_unk_20, m_unk_24);
}

void SlomoButton::SetPos(int x, int y, bool updateBounds)
{
    m_unk_20 = x;
    m_unk_24 = y;
    SetPos(x, y);
    if (updateBounds)
        m_unk_28.GetBounds(m_bounds);
}

bool SlomoButton::IsPointIn(int x, int y) const
{
    const int px = x;
    const int py = y;
    return px >= m_bounds.m_unk_0 && py >= m_bounds.m_unk_4 &&
           px <= m_bounds.m_unk_8 && py <= m_bounds.m_unk_C;
}

void SlomoButton::SetBounds(glitch::core::recti *bounds, int x, int y)
{
    int height = bounds->m_unk_C - bounds->m_unk_4;
    int width = bounds->m_unk_8 - bounds->m_unk_0;
    int halfWidth = width / 2;
    bounds->m_unk_0 = x - halfWidth;
    int halfHeight = height / 2;
    bounds->m_unk_4 = y - halfHeight;
    bounds->m_unk_8 = x + halfWidth;
    bounds->m_unk_C = y + halfHeight;
}

glitch::core::recti &SlomoButton::GetBounds()
{
    return m_bounds;
}

void SlomoButton::Move(int, int)
{
}
