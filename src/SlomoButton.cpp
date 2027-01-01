#include "glitch/ps/PSConstants.h"
#include "game/SlomoButton.h"
#include "game/CBulletTime.h"
#include "game/MpManager.h"
#include "glitch/core/irrMath.h"

static const int MAX_DRAG = 25;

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

// inline in the header of the original
HEADER_INLINE void FlashEventableObject::SetState(int state)
{
    switch (m_unk_8)
    {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        return;
    }

    eState previousState = m_unk_4;
    if (state != previousState)
    {
        m_unk_4 = static_cast<eState>(state);
        OnStateChange(previousState);
    }
}

SlomoButton::SlomoButton(int id)
    : m_bounds(), m_unk_190(1.0f)
{
    m_unk_28 = "btn_jump";
    m_unk_50 = !GetMpManager()->IsMultiplayerGame() ? "slomo_icon" : "btn_jumpicon";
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
    SetState(E_STATE_0);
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
    int positionX = m_unk_20;
    int positionY = m_unk_24;
    const int length = static_cast<int>(sqrt(static_cast<double>(x) * x + y * y));
    int distance = length <= MAX_DRAG ? length : MAX_DRAG;

    if (y == 0) {
        positionX += x > 0 ? distance : -distance;
    } else if (static_cast<float>(glitch::core::abs_(x)) / static_cast<float>(glitch::core::abs_(y)) == 2147483648.0f) {
        positionX += x > 0 ? distance : -distance;
    } else {
        const float slope = static_cast<float>(glitch::core::abs_(x)) / static_cast<float>(glitch::core::abs_(y));
        if (slope == 2147483648.0f) {
            positionX += x > 0 ? distance : -distance;
        } else {
            const float offsetY = sqrtf(distance * distance / (slope * slope + 1.0f));
            positionY += y > 0 ? static_cast<int>(offsetY) : static_cast<int>(-offsetY);
            positionX += x > 0 ? static_cast<int>(slope * offsetY) : -static_cast<int>(slope * offsetY);
        }
    }
    m_unk_50.SetPosition(positionX, positionY);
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
    return m_bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

void SlomoButton::SetBounds(glitch::core::recti *bounds, int x, int y)
{
    int height = bounds->LowerRightCorner.Y - bounds->UpperLeftCorner.Y;
    int width = bounds->LowerRightCorner.X - bounds->UpperLeftCorner.X;
    int halfWidth = width / 2;
    bounds->UpperLeftCorner.X = x - halfWidth;
    int halfHeight = height / 2;
    bounds->UpperLeftCorner.Y = y - halfHeight;
    bounds->LowerRightCorner.X = x + halfWidth;
    bounds->LowerRightCorner.Y = y + halfHeight;
}

glitch::core::recti &SlomoButton::GetBounds()
{
    return m_bounds;
}

void SlomoButton::Move(int, int)
{
}
