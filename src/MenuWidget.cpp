// MenuWidget.cpp
#include "game/MenuWidget.h"
#include "game/FlashManager.h"
#include "game/MyMenuFX.h"
#include "gameswf/array.h"
#include "gameswf/edit_text_character.h"

extern void *g_0051f988;

static inline const char* TuStringCStr(const gameswf::tu_string* value)
{
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(value);
    if (raw[0] == 0xFF) {
        return value->m_unk_C;
    }
    return reinterpret_cast<const char*>(raw + 1);
}

void MenuWidget::UpdateLocalization()
{
}

bool MenuWidget::IsVisible() const
{
    return m_isVisible;
}

bool MenuWidget::AutoHide() const
{
    return true;
}

void MenuWidget::OnEvent(RenderFX::Event&)
{
}

gameswf::edit_text_character* MenuWidget::GetCharacter()
{
    return m_character;
}

MenuWidget::~MenuWidget()
{
    *reinterpret_cast<void**>(this) = &g_0051f988;
}

void MenuWidget::Enable()
{
    gameswf::array<gameswf::character*>* buttons =
        reinterpret_cast<gameswf::array<gameswf::character*>*>(
            m_renderFX->FindCharacters(m_character, "btn", 1));

    for (int i = 0; i < buttons->m_unk_4; ++i) {
        gameswf::character* button =
            reinterpret_cast<gameswf::character**>(const_cast<char*>(buttons->m_unk_0))[i];
        m_renderFX->SetEnabled(button, true);
    }

    m_unk_11 = true;
}

MenuWidget::MenuWidget(const char* name)
    : m_character(0)
    , m_renderFX(FlashManager::GetInstance()->m_myMenuFX)
    , m_unk_C(0)
    , m_isVisible(false)
    , m_unk_11(true)
{
    *reinterpret_cast<void**>(this) = &g_0051f988;

    m_character = FlashManager::GetInstance()->m_myMenuFX->Find(name);
    if (!m_character) {
        printf("assert %s failed(%d) %s\n", "m_character", 0x14,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/MenuWidget.cpp");
        if (!m_character) {
            return;
        }
    }

    m_character->m_unk_9B = m_isVisible;
}

void MenuWidget::Hide(bool animated)
{
    m_isVisible = false;
    if (animated && m_renderFX->PlayAnim(m_character, "fade_out", 0)) {
        return;
    }

    m_character->m_unk_9B = false;
}

void MenuWidget::Disable()
{
    gameswf::array<gameswf::character*>* buttons =
        reinterpret_cast<gameswf::array<gameswf::character*>*>(
            m_renderFX->FindCharacters(m_character, "btn", 2));

    for (int i = 0; i < buttons->m_unk_4; ++i) {
        gameswf::character* button =
            reinterpret_cast<gameswf::character**>(const_cast<char*>(buttons->m_unk_0))[i];
        if (button->m_unk_9B) {
            m_renderFX->SetEnabled(button, false);
        }
    }

    m_unk_11 = false;
}

void MenuWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;

    std::string characterName(TuStringCStr(m_character->gameswf::character::m_tu_string));

    m_character->m_unk_9B = true;
    m_renderFX->PlayAnim(m_character, "fade_in", 0);
}
