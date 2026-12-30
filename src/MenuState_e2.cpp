#include "game/MenuState.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MenuWidget.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "glitch/core/position2d.h"
#include <string.h>

static FlashEventManager *GetFlashEventManager();

static inline const char *TuStringCStr(const gameswf::tu_string *string)
{
    const unsigned char *raw = reinterpret_cast<const unsigned char *>(string);
    if (raw[0] == 0xff)
        return string->m_unk_C;
    return reinterpret_cast<const char *>(raw + 1);
}

static inline int TuStringLength(const gameswf::tu_string *string)
{
    const signed char *raw = reinterpret_cast<const signed char *>(string);
    if (raw[0] == -1)
        return *reinterpret_cast<const int *>(raw + 4);
    return raw[0];
}

static inline gameswf::character *CharacterAt(
    gameswf::array<gameswf::character *> *characters, int index)
{
    gameswf::character **items = reinterpret_cast<gameswf::character **>(
        const_cast<char *>(characters->m_unk_0));
    return items[index];
}

void MenuState::DoClickOnButton(FlashEventableObject *button)
{
    if (button == 0 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_1 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_4 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_3 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_5) {
        return;
    }

    SEventInfo event;
    event.m_weaponSwitcher = button;
    event.m_unk_4 = 5;
    event.m_unk_8 = true;
    event.m_unk_C = 0;
    glitch::core::position2d<int> xPosition = button->GetPos();
    event.m_unk_10 = event.m_unk_18 = xPosition.X;
    glitch::core::position2d<int> yPosition = button->GetPos();
    event.m_unk_14 = event.m_unk_1C = yPosition.Y;
    event.m_unk_20 = button->m_unk_8;
    event.m_unk_24 = false;

    HandleEvent(event);

    event.m_unk_4 = 2;
    event.m_unk_8 = false;
    event.m_unk_C = 5;
    HandleEvent(event);
}

void MenuState::DoClickOnButton(FlashEventableObject *button, int x, int y)
{
    if (button == 0 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_1 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_4 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_3 ||
        button->m_unk_4 == FlashEventableObject::E_STATE_5) {
        return;
    }

    SEventInfo event;
    event.m_weaponSwitcher = button;
    event.m_unk_4 = 5;
    event.m_unk_8 = true;
    event.m_unk_C = 0;
    event.m_unk_10 = event.m_unk_18 = x;
    event.m_unk_14 = event.m_unk_1C = y;
    event.m_unk_20 = button->m_unk_8;
    event.m_unk_24 = false;

    HandleEvent(event);

    event.m_unk_4 = 2;
    event.m_unk_8 = false;
    event.m_unk_C = 5;
    HandleEvent(event);
}

void MenuState::SetEnableOtherFlashObjects(bool enable) const
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        if (m_unk_BC != index) {
            m_unk_5C[index]->SetState(
                enable ? FlashEventableObject::E_STATE_0 : FlashEventableObject::E_STATE_1);
        }
    }
}

void MenuState::FocusButton(int index)
{
    int count = static_cast<int>(m_unk_5C.size());
    if (count == 0)
        return;

    if (index < 0) {
        index = count - 1;
    } else if (index >= count) {
        index = 0;
    }

    int previousIndex = m_unk_A4;
    if (previousIndex != -1 &&
        m_unk_5C[previousIndex]->m_unk_4 == FlashEventableObject::E_STATE_8) {
        m_unk_5C[previousIndex]->SetState(FlashEventableObject::E_STATE_0);
    }

    m_unk_A8 = m_unk_A4;
    m_unk_A4 = index;
    m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

bool MenuState::AllButtonsReady() const
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        FlashEventableObject::eState state = m_unk_5C[index]->m_unk_4;
        if (state != FlashEventableObject::E_STATE_0 &&
            state != FlashEventableObject::E_STATE_1 &&
            state != FlashEventableObject::E_STATE_4 &&
            state != FlashEventableObject::E_STATE_8) {
            return false;
        }
    }
    return true;
}

void MenuState::FindAndRegisterBackButton()
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        FlashEventableObject *button = m_unk_5C[index];
        int id = button->m_unk_8;
        if (id == 0x104 || id == 0x14 || id == 0x55) {
            m_flashEventableObject = button;
            m_unk_B0 = index;
            break;
        }
    }
}

void MenuState::FocusButtonById(int id)
{
    int count = static_cast<int>(m_unk_5C.size());
    if (count == 0)
        return;

    for (int index = 0; index < count; ++index) {
        if (m_unk_5C[index]->m_unk_8 == id) {
            FocusButton(index);
            break;
        }
    }
}

void MenuState::OnEvent(RenderFX::Event &)
{
}

void MenuState::Create()
{
}

void MenuState::Show()
{
    m_unk_9C = FlashManager::GetInstance()->GetDepth();
}

void MenuState::HideAllElements()
{
    gameswf::root *root = FlashManager::GetInstance()->GetFlashRoot();
    gameswf::array<gameswf::character *> *characters =
        FlashManager::GetInstance()->FindCharacters(root->m_root_movie.m_traits_info, 0, 0);

    for (int index = 0; index < characters->m_unk_4; ++index) {
        if (CharacterAt(characters, index)->is(2) ||
            CharacterAt(characters, index)->is(0x20)) {
            gameswf::character *character = CharacterAt(characters, index);
            if (TuStringLength(character->m_tu_string) > 1 &&
                strcmp(TuStringCStr(character->m_tu_string), "widgetHUD") != 0) {
                character->m_unk_9B = false;
            }
        }
    }
}

bool MenuState::WidgetAnimationPlaying() const
{
    for (int index = 0;
         index < FlashManager::GetInstance()->GetWidgetsCount();
         ++index) {
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(index);
        if (widget->IsVisible()) {
            gameswf::edit_text_character *character = widget->GetCharacter();
            if (character->get_play_state() != 1)
                return true;
        }
    }
    return false;
}

void MenuState::Hide()
{
    bool animationsEnabled = FlashManager::GetInstance()->AreAnimsEnabled();
    if (m_unk_9C == 1) {
        for (int index = 0;
             index < FlashManager::GetInstance()->GetWidgetsCount();
             ++index) {
            MenuWidget *widget = FlashManager::GetInstance()->GetWidget(index);
            if (widget != 0 && widget->IsVisible() && widget->AutoHide()) {
                widget->Hide(animationsEnabled);
            }
        }
    }

    m_unk_9C = 0;
}

MenuState::~MenuState()
{
    GetFlashEventManager()->RemoveAllObjects();
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        if (m_unk_5C[index] != 0)
            delete m_unk_5C[index];
    }
}
