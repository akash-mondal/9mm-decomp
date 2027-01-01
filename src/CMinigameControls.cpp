// MinigameControls.cpp
// The small games inside a level: picking the right words in an interrogation, steering a crane, hitting a button in time and drawing gestures.
#include "game/CMinigameControls.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGesture.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/CTrophyManager.h"
#include "game/EvGeneric.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoystick.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/MinigameArea.h"
#include "game/MyMenuFX.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/matrix.h"
#include "gameswf/rect.h"
#include "glitch/core/dimension2d.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/scene/ISceneNode.h"
#include <algorithm>
#include <float.h>
#include <stdio.h>

extern int g_ScreenW;
extern int g_ScreenH;
extern bool g_bFailedMinigame;

void GXCharToChar(char *, const char *, bool);
int random(int);
int random(int, int);
float getRand(float, float);
HEADER_INLINE int IntRemap1(int, int, int, int, int);
HEADER_INLINE float LinearUpFlatDown(float, float, float, float, float);
namespace glitch { namespace core { char *tolower(char *, const char *); } }

enum {
    EVENT_MINIGAME_FINISHED = 0x22,
    MINIGAME_AREA_ID = 6,
    CRANE_TARGET_ID = 0x14FA,
    LEVEL_WITH_JUMP = 8,
    WORD_SLOT_COUNT = 8,
    WORD_FADE_TIME = 250,
    WORD_UPDATE_TIME = 250,
    COUNTER_TEXT_ID = 1184
};

enum { MODE_WORDS = 0, MODE_BUTTON = 1, MODE_CRANE = 2 };

enum ECraneState { CRANE_EMPTY = 0, CRANE_TO_CARGO = 1, CRANE_GRABBING = 2, CRANE_LOADED = 3, CRANE_TO_TARGET = 4, CRANE_RELEASING = 5 };

enum EWordState { WORD_HIDDEN = 0, WORD_SHOWN = 1, WORD_FADING = 2 };

const char *beginSound = "sfx_qte_arrow_popup";
const char *successSound = "sfx_dealer_int_good_answer";
const char *failureSound = "sfx_dealer_int_wrong_answer";

// left, right, bottom, top
float kCraneBounds[4] = {-1600.0f, 150.0f, -180.0f, 280.0f};
float kCraneCrateBounds[8] = {-960.0f, -445.0f, -181.0f, 116.0f, -192.0f, 151.0f, 120.0f, 281.0f};
float kCraneCratesCount = 2;

static const glitch::core::position2d<int> k_linePoints[4] = {
    glitch::core::position2d<int>(130, 250), glitch::core::position2d<int>(360, 250),
    glitch::core::position2d<int>(430, 270), glitch::core::position2d<int>(430, 40)};
static const glitch::core::dimension2d<int> kTouchArea(180, 50);
static const glitch::core::dimension2d<int> kRandomOffset(20, 10);
static const glitch::video::SColor kColorUseful(255, 0, 255, 0);
static const glitch::video::SColor kColorHint(255, 255, 0, 0);
static const glitch::video::SColor kColorWrong(255, 128, 128, 128);
static const glitch::video::SColor kColorSuccess(255, 0, 255, 0);
static const glitch::video::SColor kColorFailed(255, 255, 0, 0);
static const glitch::core::vector2df kUsefulWordDest(g_ScreenW - 20, g_ScreenH - 20);

CMinigameControls *CMinigameControls::Singleton = 0;

// 0 outside of the range from start to end, rises until full, stays 1 and falls again from fall on
DEFINED_IN_HEADER(float LinearUpFlatDown(float value, float start, float full, float fall, float end)
{
    if (value < start)
        return 0.0f;
    if (value < full)
        return (value - start) / (full - start);
    if (value < fall)
        return 1.0f;
    if (value < end)
        return (end - value) / (end - fall);
    return 0.0f;
})

DEFINED_IN_HEADER(int IntRemap1(int value, int fromMin, int fromMax, int toMin, int toMax)
{
    int range = fromMax - fromMin;
    if (range == 0)
        return (toMax + toMin) / 2;
    return ((static_cast<long long>(value) - fromMin) * 2 * (toMax - toMin) + range) / (static_cast<long long>(range) * 2) + toMin;
})

DEFINED_IN_HEADER(int CMinigameControls::GetType() const
{
    return 0x1D;
})

DEFINED_IN_HEADER(void CMinigameControls::Update(int)
{
})

static inline float InfiniteToZero(float value)
{
    return value >= -FLT_MAX && value <= FLT_MAX ? value : 0.0f;
}

static inline void Translate(gameswf::matrix &matrix, float x, float y)
{
    matrix.m_unk_8 = InfiniteToZero(matrix.m_unk_0 * x + matrix.m_unk_4 * y + matrix.m_unk_8);
    matrix.m_unk_14 = InfiniteToZero(matrix.m_unk_C * x + matrix.m_unk_10 * y + matrix.m_unk_14);
}

static inline float LinearRemap(float value, float fromMin, float fromMax, float toMin, float toMax)
{
    if (fromMax - fromMin == 0.0f)
        return (toMax + toMin) * 0.5f;
    return (value - fromMin) / (fromMax - fromMin) * (toMax - toMin) + toMin;
}

static inline int IntRemapClamped(int value, int fromMin, int fromMax, int toMin, int toMax)
{
    if (value <= fromMin)
        return toMin;
    return IntRemap1(value, fromMin, fromMax, toMin, toMax);
}

static inline const char *GetText(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

glitch::core::vector2df GetWordSlotPos(int index)
{
    int rowHeight = (g_ScreenH - 50) / 5;
    float x = index < 4 ? g_ScreenW * 0.3f : g_ScreenW * 0.7f;
    return glitch::core::vector2df(static_cast<int>(x), rowHeight + 28 + index % 4 * rowHeight);
}

bool CMinigameControls::started()
{
    return m_unk_14;
}

bool CMinigameControls::completed()
{
    return m_unk_14 && m_unk_20 <= 0;
}

void CMinigameControls::setProgress(int value, int value2)
{
    m_unk_DC = value;
    m_unk_E0 = value2;
}

int CMinigameControls::getUsefulWordsCount()
{
    return m_usefulWordsCount;
}

void CMinigameControls::UpdateWordsHighlight() const
{
    if (m_unk_A0.empty()) {
        FlashManager::GetInstance()->SetVisible("hint_text", false, false);
        return;
    }
    FlashManager::GetInstance()->SetVisible("hint_text", true, false);

    bool found = false;
    std::vector<SWordSlot>::const_iterator largest;
    for (std::vector<SWordSlot>::const_iterator slot = m_unk_A0.begin(); slot != m_unk_A0.end(); ++slot) {
        if (slot->m_unk_2C && slot->m_unk_0 == WORD_SHOWN) {
            found = true;
            largest = slot;
        }
    }
    if (!found)
        return;

    for (std::vector<SWordSlot>::const_iterator slot = m_unk_A0.begin(); slot != m_unk_A0.end(); slot++) {
        if (slot->m_unk_2C && slot->m_unk_0 == WORD_SHOWN && slot->m_unk_10 >= largest->m_unk_10)
            largest = slot;
    }
    FlashManager::GetInstance()->SetPosition("hint_text", static_cast<int>(largest->m_unk_8.X), static_cast<int>(largest->m_unk_8.Y));
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

void CMinigameControls::OnEvent(int type, const void *data)
{
    if (type != 5)
        return;
    if (strcmp(*static_cast<const char *const *>(data), "CRANE_GRAB_BOTTLE") == 0 && m_unk_6C == CRANE_GRABBING && !m_unk_80) {
        m_unk_80 = true;
        m_unk_74 = m_unk_138->m_unk_58 - m_unk_68->getAbsolutePosition();
        VoxSoundManager::GetInstance()->Play("sfx_crane_grab_butane_tank", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}

void CMinigameControls::LowerCrane()
{
    if ((m_unk_6C == CRANE_EMPTY || m_unk_6C == CRANE_LOADED) && m_unk_70) {
        m_unk_6C = m_unk_6C == CRANE_EMPTY ? CRANE_TO_CARGO : CRANE_TO_TARGET;

        glitch::core::vector3df position = m_unk_68->getAbsolutePosition();
        const glitch::core::vector3df &target = m_unk_6C == CRANE_TO_CARGO ? m_unk_138->m_unk_58 : m_unk_13C->m_unk_58;
        glitch::core::vector3df distance = target - position;
        if (distance.X > 0.0f) {
            m_unk_58 = 0.04f;
            m_unk_88[0] = -10000.0f;
            m_unk_88[1] = distance.X + m_unk_50;
        } else {
            m_unk_58 = -0.04f;
            m_unk_88[0] = distance.X + m_unk_50;
            m_unk_88[1] = 10000.0f;
        }
        if (distance.Y < 0.0f) {
            m_unk_5C = 0.04f;
            m_unk_88[2] = -10000.0f;
            m_unk_88[3] = m_unk_54 - distance.Y;
        } else {
            m_unk_5C = -0.04f;
            m_unk_88[2] = m_unk_54 - distance.Y;
            m_unk_88[3] = 10000.0f;
        }
        m_unk_84 = m_unk_88;
    }
}

bool CMinigameControls::success()
{
    bool result;
    if (!m_unk_14)
        result = m_unk_15;
    else
        result = m_unk_20 <= 0;
    return result;
}

bool CMinigameControls::timeout()
{
    if (!m_unk_14)
        return false;
    if (m_unk_10 == "words")
        return m_unk_40 >= m_unk_B0;
    if (m_unk_24[m_unk_1C] < 0)
        return false;
    if (m_unk_1C < 2 && m_unk_24[m_unk_1C + 1] >= 0)
        return false;
    return m_unk_40 >= m_unk_24[m_unk_1C];
}

void CMinigameControls::StopRailMoveSound()
{
    VoxSoundManager::GetInstance()->Stop("sfx_crane_rail_move_start_loop", 0);
    VoxSoundManager::GetInstance()->Play("sfx_crane_rail_move_end", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void CMinigameControls::moveCrane(float x, float y)
{
    if (m_unk_6C == CRANE_TO_CARGO || m_unk_6C == CRANE_TO_TARGET || m_unk_6C == CRANE_RELEASING || m_unk_6C == CRANE_GRABBING)
        return;

    if (x == 0.0f && y == 0.0f) {
        if (m_unk_58 != 0.0f || m_unk_5C != 0.0f)
            StopRailMoveSound();
        FlashManager::GetInstance()->GotoFrame("btn_crane_up", "activated", false);
        FlashManager::GetInstance()->GotoFrame("btn_crane_down", "activated", false);
        FlashManager::GetInstance()->GotoFrame("btn_crane_left", "activated", false);
        FlashManager::GetInstance()->GotoFrame("btn_crane_right", "activated", false);
    }

    if (x > 0.19f) {
        m_unk_58 = 0.2f;
        FlashManager::GetInstance()->GotoFrame("btn_crane_right", "pressed", false);
    } else if (x < -0.19f) {
        m_unk_58 = -0.2f;
        FlashManager::GetInstance()->GotoFrame("btn_crane_left", "pressed", false);
    } else {
        m_unk_58 = 0.0f;
    }

    if (y > 0.19f) {
        m_unk_5C = 0.2f;
        FlashManager::GetInstance()->GotoFrame("btn_crane_down", "pressed", false);
    } else if (y < -0.19f) {
        m_unk_5C = -0.2f;
        FlashManager::GetInstance()->GotoFrame("btn_crane_up", "pressed", false);
    } else {
        m_unk_5C = 0.0f;
    }
}

void CMinigameControls::stopCrane()
{
    FlashManager::GetInstance()->GotoFrame("btn_crane_up", "activated", false);
    FlashManager::GetInstance()->GotoFrame("btn_crane_down", "activated", false);
    FlashManager::GetInstance()->GotoFrame("btn_crane_left", "activated", false);
    FlashManager::GetInstance()->GotoFrame("btn_crane_right", "activated", false);
    moveCrane(0.0f, 0.0f);
}

void PlayFailureSound()
{
    VoxSoundManager::GetInstance()->Play(failureSound, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    g_bFailedMinigame = true;
}

void PlaySuccessSound()
{
    VoxSoundManager::GetInstance()->Play(successSound, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void CMinigameControls::stopWords()
{
    FlashManager *flashManager = FlashManager::GetInstance();
    if (m_unk_14) {
        if (m_unk_B8 == m_usefulWordsCount) {
            PlaySuccessSound();
        } else {
            PlayFailureSound();
            CGameProgress::GetInstance()->m_trophyManager.OnInterrogationMistake();
        }
    }
    m_unk_14 = false;
    flashManager->FindElement("tick_no")->m_unk_9B = 0;
    flashManager->FindElement("tick_yes")->m_unk_9B = 0;
    flashManager->SetVisible("txt_bg", false, false);
    flashManager->SetVisible("time_left", false, false);
    flashManager->SetVisible("time_left_icon", false, false);
    flashManager->SetVisible("txt_counter", false, false);
    flashManager->SetVisible("hint_text", false, false);
    if (m_unk_3C) {
        CLevel::GetLevel()->HideMessages();
        m_unk_3C = false;
    }
    for (int i = 0; i < m_unk_A0.size(); ++i)
        flashManager->SetVisible(m_unk_A0[i].m_unk_34, false, false);
}

void CMinigameControls::reset()
{
    if (!m_unk_14)
        return;
    m_unk_15 = m_unk_20 <= 0;
    m_unk_14 = false;
    if (m_unk_10 == "crane") {
        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID))->HideAll();
    } else if (m_unk_10 == "words") {
        stopWords();
    } else {
        if (m_unk_3C) {
            CLevel::GetLevel()->HideMessages();
            m_unk_3C = false;
        }
        MinigameArea *area = static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID));
        if (!m_unk_15)
            area->HideAll();
    }
}

void CMinigameControls::stop()
{
    m_unk_15 = completed();
    if (m_unk_14) {
        if (m_unk_15) {
            if (CGameProgress::GetInstance()->m_unk_0 == LEVEL_WITH_JUMP)
                VoxSoundManager::GetInstance()->Play("sfx_fs_jump_concrete_int", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            else
                PlaySuccessSound();
        } else {
            PlayFailureSound();
        }
    }
    reset();
}

void PlayBeginSound()
{
    VoxSoundManager::GetInstance()->Play(beginSound, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void CMinigameControls::startWords(int question, int time, int maxVisibleWords, int neededWords, int usefulChance, int usefulTime, int wrongTime, const char *name)
{
    m_unk_14 = true;
    m_unk_10 = "words";
    m_unk_4C = MODE_WORDS;
    m_unk_20 = 1;
    m_unk_40 = 0;
    m_unk_1C = 0;
    m_unk_44.X = -1;
    m_unk_44.Y = -1;
    m_unk_AC = question;
    m_unk_B0 = time;
    m_unk_B4 = maxVisibleWords;
    m_unk_B8 = neededWords;
    m_unk_BC = usefulChance;
    m_unk_C0 = usefulTime;
    m_unk_C4 = wrongTime;
    m_usefulWordsCount = 0;
    m_unk_CC = 0;
    m_unk_D0 = -1;
    m_unk_D4 = 0;
    m_unk_D8 = 1.0f;
    m_unk_98 = false;
    m_unk_3C = false;

    m_unk_A0.resize(WORD_SLOT_COUNT);
    for (unsigned int i = 0; i < m_unk_A0.size(); ++i) {
        m_unk_A0.begin()[i].m_unk_0 = WORD_HIDDEN;
        m_unk_A0.begin()[i].m_unk_18.Alpha = 0;
        sprintf(m_unk_A0[i].m_unk_34, "txt_minigame%d", i + 1);
    }

    FlashManager::GetInstance()->SetVisible("time_left", true, false);
    FlashManager::GetInstance()->SetVisible("time_left_icon", true, false);
    FlashManager::GetInstance()->SetVisible("txt_counter", true, false);

    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_4C;

    char id[64];
    int number = (question + 1) / 2;
    sprintf(id, "STR_%s_%d_RIGHT_FIRST", name, number);
    int firstRight = Application::GetInstance()->m_unk_44->GetStringIdFromName(id);
    sprintf(id, "STR_%s_%d_RIGHT_LAST", name, number);
    int lastRight = Application::GetInstance()->m_unk_44->GetStringIdFromName(id);
    sprintf(id, "STR_%s_%d_WRONG_FIRST", name, number);
    int firstWrong = Application::GetInstance()->m_unk_44->GetStringIdFromName(id);
    sprintf(id, "STR_%s_%d_WRONG_LAST", name, number);
    int lastWrong = Application::GetInstance()->m_unk_44->GetStringIdFromName(id);
    sprintf(id, "STR_%s_%d_QUESTION", name, number);
    CLevel::GetLevel()->ShowMessageEx(id, 0, false, false);
    m_unk_3C = true;

    application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_48;

    m_unk_E4.clear();
    for (int i = firstRight; i <= lastRight; ++i)
        m_unk_E4.push_back(i);
    std::random_shuffle(m_unk_E4.begin(), m_unk_E4.end());

    m_unk_10C.clear();
    for (int i = firstWrong; i <= lastWrong; ++i)
        m_unk_10C.push_back(i);
    std::random_shuffle(m_unk_10C.begin(), m_unk_10C.end());

    PlayBeginSound();
}

void CMinigameControls::SetWordIcon(SWordSlot slot, EIconType icon)
{
    FlashManager *flashManager = FlashManager::GetInstance();
    gameswf::character *element = flashManager->FindElement(slot.m_unk_34);
    gameswf::rect bound;
    glitch::core::recti bounds;
    flashManager->GetBounds(bounds, slot.m_unk_34);
    element->get_bound(&bound);

    const gameswf::rect &textRect = static_cast<gameswf::edit_text_character *>(element)->m_rect;
    float x = (bound.m_unk_4 + bound.m_unk_0) * 0.5f / 20.0f;
    float y = (bound.m_unk_C + bound.m_unk_8) * 0.5f / 20.0f;
    x = (textRect.m_unk_4 - textRect.m_unk_0) / 20.0f * 0.5f + g_ScreenW / 10 + x;

    switch (icon) {
    case ICON_NONE:
        flashManager->SetVisible(slot.m_unk_34, true, false);
        break;
    case ICON_RIGHT: {
        std::string rightName(slot.m_unk_34);
        rightName += "_ok";
        int left = static_cast<int>(slot.m_unk_8.X);
        int top = static_cast<int>(slot.m_unk_8.Y);
        flashManager->GetPosition(slot.m_unk_34, left, top);
        flashManager->SetVisible(slot.m_unk_34, false, false);
        flashManager->SetPosition(rightName.c_str(), left, top);

        Application *application = Application::GetInstance();
        application->m_unk_44 = application->m_unk_4C;
        char text[64];
        GXCharToChar(text, GetText(slot.m_unk_30), false);
        application = Application::GetInstance();
        application->m_unk_44 = application->m_unk_48;
        flashManager->SetText(rightName.c_str(), text, true);
        flashManager->SetVisible(rightName.c_str(), false, false);

        FlashManager::GetInstance()->FindElement("tick_no")->m_unk_9B = 0;
        gameswf::character *tick = FlashManager::GetInstance()->FindElement("tick_yes");
        tick->m_unk_9B = 1;
        flashManager->GotoFrame("tick_yes", "start", true);
        flashManager->m_myMenuFX->RenderFX::SetPosition(tick, static_cast<int>(x), static_cast<int>(y));
        break;
    }
    case ICON_WRONG: {
        gameswf::character *tick = FlashManager::GetInstance()->FindElement("tick_no");
        flashManager->GotoFrame("tick_no", "start", true);
        tick->m_unk_9B = 1;
        FlashManager::GetInstance()->FindElement("tick_yes")->m_unk_9B = 0;
        flashManager->m_myMenuFX->RenderFX::SetPosition(tick, static_cast<int>(x), static_cast<int>(y));
        break;
    }
    }
}

void CMinigameControls::setupHud()
{
    MinigameArea *area = static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID));
    if (!area)
        return;

    if (m_unk_10 == "crane") {
        area->ShowCraneButtons(m_unk_144, m_unk_148);
        FlashJoystick *joystick = static_cast<FlashJoystick *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetButton(0));
        joystick->ForceActiveState();
        joystick->SetAlpha(1.0f);
        joystick->FadeIn();
        FlashManager::GetInstance()->SetVisible("btn_crane_up", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_down", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_left", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_right", true, false);
    } else if (m_unk_10 == "line") {
        area->ShowLine(m_unk_18, m_unk_1C);
        Application::GetInstance()->m_unk_99 = true;
        if (m_unk_1C >= 3 || m_unk_30[m_unk_1C].empty()) {
            if (m_unk_3C) {
                CLevel::GetLevel()->HideMessages();
                m_unk_3C = false;
            }
        } else {
            CLevel::GetLevel()->ShowMessageEx(m_unk_30[m_unk_1C].c_str(), 0, false, false);
            m_unk_3C = true;
        }
    } else if (m_unk_10 == "circle") {
        area->ShowCircle(m_unk_1C >= 3);
        if (m_unk_1C >= 3 || m_unk_30[m_unk_1C].empty()) {
            if (m_unk_3C) {
                CLevel::GetLevel()->HideMessages();
                m_unk_3C = false;
            }
        } else {
            CLevel::GetLevel()->ShowMessageEx(m_unk_30[m_unk_1C].c_str(), 0, false, false);
            m_unk_3C = true;
        }
    } else if (m_unk_10 == "button") {
        int isCompleted = m_unk_14 ? m_unk_20 <= 0 : 0;
        Application::GetInstance()->m_unk_99 = false;
        area->ShowBadgeButton(isCompleted, m_unk_14C.X, m_unk_14C.Y);
    }
}

void CMinigameControls::startButton(int x, int y, int time)
{
    m_unk_14 = true;
    m_unk_4C = MODE_BUTTON;
    m_unk_10 = "button";
    m_unk_20 = 1;
    m_unk_24[0] = time;
    m_unk_24[1] = -1;
    m_unk_24[2] = -1;
    m_unk_30[0] = "";
    m_unk_30[1] = "";
    m_unk_30[2] = "";
    m_unk_3C = false;
    m_unk_1C = 0;
    m_unk_40 = 0;
    glitch::core::tolower(&m_unk_10[0], &m_unk_10[0]);
    glitch::core::tolower(&m_unk_18[0], &m_unk_18[0]);
    m_unk_44.X = -1;
    m_unk_44.Y = -1;
    m_unk_14C.X = x;
    m_unk_14C.Y = y;
    setupHud();
    PlayBeginSound();
}

void CMinigameControls::startCrane(int craneId, int cargoId, const char *text, const char *text2, const char *text3)
{
    m_unk_14 = true;
    m_unk_10 = "crane";
    m_unk_4C = MODE_CRANE;
    m_unk_6C = CRANE_EMPTY;
    m_unk_84 = kCraneBounds;
    m_unk_70 = false;
    m_unk_80 = false;
    m_unk_20 = 1;
    m_unk_40 = 0;
    m_unk_1C = 0;
    m_unk_3C = false;
    m_unk_50 = 100.0f;
    m_unk_54 = -100.0f;
    m_unk_44.X = -1;
    m_unk_44.Y = -1;
    m_unk_134 = CLevel::GetLevel()->FindObject(craneId);
    m_unk_140 = text;
    m_unk_144 = text2;
    m_unk_148 = text3;
    m_unk_60 = m_unk_134->GetSceneNode()->getSceneNodeFromUID("ROOT-node");
    m_unk_64 = m_unk_134->GetSceneNode()->getSceneNodeFromUID("horizontal-node");
    m_unk_68 = m_unk_134->GetSceneNode()->getSceneNodeFromUID("crane_head-node");
    m_unk_134->m_animationComponent->PlayAnimation("c02_pick", 0);
    m_unk_134->m_animationComponent->SetLoop(false);
    m_unk_134->m_animationComponent->SetSpeed(0.0f);
    m_unk_134->m_animationComponent->m_unk_1D8.AddComponent(this);
    m_unk_138 = CLevel::GetLevel()->FindObject(cargoId);
    m_unk_13C = CLevel::GetLevel()->FindObject(CRANE_TARGET_ID);
    VoxSoundManager::GetInstance()->Play("sfx_activate_crane_idle_loop", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    setupHud();
}

void CMinigameControls::updateTouch(bool isTouched, glitch::core::position2d<int> position, bool)
{
    if (!m_unk_14)
        return;

    if (isTouched) {
        if (m_unk_10 == "crane") {
        } else if (m_unk_10 == "words") {
            for (int i = 0; i != m_unk_A0.size(); ++i) {
                SWordSlot &slot = m_unk_A0[i];
                const bool isHit = slot.m_unk_0 == WORD_SHOWN && (slot.m_unk_1C.UpperLeftCorner.X <= position.X && slot.m_unk_1C.UpperLeftCorner.Y <= position.Y && slot.m_unk_1C.LowerRightCorner.X >= position.X && slot.m_unk_1C.LowerRightCorner.Y >= position.Y);
                if (isHit) {
                    if (slot.m_unk_2C) {
                        SetWordIcon(slot, ICON_RIGHT);
                        ++m_usefulWordsCount;
                        m_unk_D8 = 1.5f;
                        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_good_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                    } else {
                        SetWordIcon(slot, ICON_WRONG);
                        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                        CGameProgress::GetInstance()->m_trophyManager.OnInterrogationMistake();

                        // a mistake also takes one of the useful words away
                        std::vector<int> usefulSlots;
                        for (int j = 0; j < m_unk_A0.size(); ++j) {
                            if (m_unk_A0[j].m_unk_0 == WORD_SHOWN && m_unk_A0[j].m_unk_2C)
                                usefulSlots.push_back(j);
                        }
                        if (!usefulSlots.empty()) {
                            int index = usefulSlots[random(usefulSlots.size())];
                            m_unk_A0[index].m_unk_0 = WORD_FADING;
                            m_unk_A0[index].m_unk_4 = 0;
                            m_unk_A0[index].m_unk_2D = false;
                            m_unk_A0[index].m_unk_48 = m_unk_A0[index].m_unk_10;
                        }
                    }
                    slot.m_unk_0 = WORD_FADING;
                    SetWordIcon(slot, ICON_NONE);
                    slot.m_unk_4 = 0;
                    slot.m_unk_2D = true;
                    slot.m_unk_48 = slot.m_unk_10;
                    slot.m_unk_4C = slot.m_unk_8;
                    break;
                }
            }
        } else if (m_unk_10 == "button") {
            if (static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID))->GetBadgeButtonRect().isPointInside(position)) {
                --m_unk_20;
                VoxSoundManager::GetInstance()->Play("sfx_dealer_int_good_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        }
        m_unk_44.X = position.X;
        m_unk_44.Y = position.Y;
    } else {
        if (m_unk_44.X != -1 || m_unk_44.Y != -1) {
            if (m_unk_10 == "crane") {
            } else if (m_unk_10 == "line" || m_unk_10 == "circle") {
                if (!CGesture::Singleton[0])
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 15, "../../src/Game/Gameplay/Gestures.h");
                CGesture::Singleton[0]->Reset();
            }
        }
        m_unk_44.X = -1;
        m_unk_44.Y = -1;
    }

    if (completed() && m_unk_1C < 3) {
        m_unk_1C = 3;
        setupHud();
    }
}

void CMinigameControls::start(std::string type, std::string name, int time, std::string text, int time2, std::string text2, int time3, std::string text3)
{
    m_unk_14 = true;
    m_unk_10 = type;
    m_unk_18 = name;
    m_unk_20 = 1;
    m_unk_24[0] = time;
    m_unk_24[1] = time2;
    m_unk_24[2] = time3;
    m_unk_30[0] = text;
    m_unk_30[1] = text2;
    m_unk_30[2] = text3;
    m_unk_3C = false;
    m_unk_1C = 0;
    m_unk_40 = 0;
    glitch::core::tolower(&m_unk_10[0], &m_unk_10[0]);
    glitch::core::tolower(&m_unk_18[0], &m_unk_18[0]);
    m_unk_44.X = -1;
    m_unk_44.Y = -1;
    setupHud();
    PlayBeginSound();
}

CMinigameControls::~CMinigameControls()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 131, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/MinigameControls.cpp");
    Singleton = NULL;
}

CMinigameControls::CMinigameControls()
    : IComponent(NULL), m_unk_3C(false), m_unk_98(false), m_unk_9C(-1)
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 123, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/MinigameControls.cpp");
    Singleton = this;
    m_unk_14 = false;
    m_unk_15 = false;
}

void CMinigameControls::updateTime(int delta)
{
    if (!m_unk_14)
        return;
    m_unk_40 += delta;

    if (m_unk_10 == "crane") {
        const bool wasLeft = m_unk_50 == kCraneBounds[0];
        const bool wasRight = m_unk_50 == kCraneBounds[1];
        const bool wasBottom = m_unk_54 == kCraneBounds[2];
        const bool wasTop = m_unk_54 == kCraneBounds[3];
        const float moveX = delta * m_unk_58;
        const float moveY = delta * m_unk_5C;
        m_unk_50 += moveX;
        m_unk_54 += moveY;

        bool isStopped = false;
        if (m_unk_50 < m_unk_84[0]) {
            m_unk_50 = m_unk_84[0];
            m_unk_58 = 0.0f;
            if (!wasLeft)
                isStopped = true;
        } else if (m_unk_50 > m_unk_84[1]) {
            m_unk_50 = m_unk_84[1];
            m_unk_58 = 0.0f;
            if (!wasRight)
                isStopped = true;
        }
        if (m_unk_54 < m_unk_84[2]) {
            m_unk_54 = m_unk_84[2];
            m_unk_5C = 0.0f;
            if (!wasBottom)
                isStopped = true;
        } else if (m_unk_54 > m_unk_84[3]) {
            m_unk_54 = m_unk_84[3];
            m_unk_5C = 0.0f;
            if (!wasTop)
                isStopped = true;
        }
        const float *crate = kCraneCrateBounds;
        for (int i = 0; i < kCraneCratesCount; ++i, crate += 4) {
            if (m_unk_50 > crate[0] && m_unk_50 < crate[1] && m_unk_54 > crate[2] && m_unk_54 < crate[3]) {
                m_unk_58 = 0.0f;
                m_unk_5C = 0.0f;
                m_unk_50 -= moveX;
                m_unk_54 -= moveY;
                if (!wasLeft)
                    isStopped = true;
            }
        }

        if (m_unk_58 == 0.0f && m_unk_5C == 0.0f)
            VoxSoundManager::GetInstance()->Stop("sfx_crane_rail_move_start_loop", 0);
        else if (!VoxSoundManager::GetInstance()->IsPlaying("sfx_crane_rail_move_start_loop"))
            VoxSoundManager::GetInstance()->Play("sfx_crane_rail_move_start_loop", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (isStopped)
            VoxSoundManager::GetInstance()->Play("sfx_crane_rail_move_end", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

        m_unk_60->setPosition(m_unk_60->getPosition() + glitch::core::vector3df(m_unk_50, 0.0f, 0.0f));
        m_unk_64->setPosition(m_unk_64->getPosition() + glitch::core::vector3df(m_unk_54, 0.0f, 0.0f));

        MinigameArea *area = static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID));
        if (m_unk_6C == CRANE_EMPTY) {
            glitch::core::vector3df position = m_unk_68->getAbsolutePosition();
            if (glitch::core::vector3df(position.X - m_unk_138->m_unk_58.X, position.Y - m_unk_138->m_unk_58.Y, 0.0f).getLengthSQ() < 14400.0f) {
                area->ShowCraneButtons("use", "");
                m_unk_70 = true;
            } else {
                area->ShowCraneButtons("", "");
                m_unk_70 = false;
            }
        } else if (m_unk_6C == CRANE_TO_CARGO || m_unk_6C == CRANE_TO_TARGET) {
            if (m_unk_58 == 0.0f && m_unk_5C == 0.0f) {
                float speed;
                if (m_unk_6C == CRANE_TO_CARGO) {
                    m_unk_6C = CRANE_GRABBING;
                    speed = 0.5f;
                } else {
                    m_unk_6C = CRANE_RELEASING;
                    speed = -0.5f;
                }
                m_unk_134->m_animationComponent->SetSpeed(speed);
                VoxSoundManager::GetInstance()->Play("sfx_crane_arm_move_start_loop", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        } else if (m_unk_6C == CRANE_GRABBING) {
            CAnimationComponent *animation = m_unk_134->m_animationComponent;
            if (!animation->m_unk_14 || (animation->m_controllers[0].m_unk_40 && !animation->m_controllers[0].m_unk_34)) {
                m_unk_6C = CRANE_LOADED;
                m_unk_84 = kCraneBounds;
                area->ShowCraneButtons("", "");
                VoxSoundManager::GetInstance()->Stop("sfx_crane_arm_move_start_loop", 0);
                VoxSoundManager::GetInstance()->Play("sfx_crane_arm_move_end", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        } else if (m_unk_6C == CRANE_LOADED) {
            glitch::core::vector3df position = m_unk_68->getAbsolutePosition();
            if (glitch::core::vector3df(position.X - m_unk_13C->m_unk_58.X, position.Y - m_unk_13C->m_unk_58.Y, 0.0f).getLengthSQ() < 25600.0f) {
                area->ShowCraneButtons("use", "");
                m_unk_70 = true;
            } else {
                area->ShowCraneButtons("", "");
                m_unk_70 = false;
            }
        }

        if (m_unk_6C == CRANE_RELEASING) {
            glitch::core::vector3df position = m_unk_138->m_unk_58;
            const float ground = m_unk_13C->m_unk_58.Z;
            if (position.Z - ground < 10.0f) {
                m_unk_138->SetPosition(glitch::core::vector3df(position.X, position.Y, ground));
                if (m_unk_80)
                    VoxSoundManager::GetInstance()->Play("sfx_crane_drop_butane_tank", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_80 = false;
            }
            if (!m_unk_80) {
                CAnimationComponent *animation = m_unk_134->m_animationComponent;
                if (!animation->m_unk_14 || (animation->m_controllers[0].m_unk_40 && !animation->m_controllers[0].m_unk_34)) {
                    VoxSoundManager::GetInstance()->Stop("sfx_crane_arm_move_start_loop", 0);
                    VoxSoundManager::GetInstance()->Stop("sfx_activate_crane_idle_loop", 100);
                    VoxSoundManager::GetInstance()->Play("sfx_crane_arm_move_end", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                    CLevel::GetLevel()->GetPlayerComponent()->ResetControls();
                    EvGeneric event(EVENT_MINIGAME_FINISHED);
                    GlobalEventManager::GetInstance()->raiseSync(event);
                    FlashManager::GetInstance()->SetVisible("btn_crane_up", false, false);
                    FlashManager::GetInstance()->SetVisible("btn_crane_down", false, false);
                    FlashManager::GetInstance()->SetVisible("btn_crane_left", false, false);
                    FlashManager::GetInstance()->SetVisible("btn_crane_right", false, false);
                }
            }
        }
        if (m_unk_80)
            m_unk_138->SetPosition(m_unk_68->getAbsolutePosition() + m_unk_74 + glitch::core::vector3df(delta * m_unk_58, delta * m_unk_5C, 0.0f));
    } else if (m_unk_10 == "words") {
        m_unk_CC += delta;
        if (m_unk_CC >= WORD_UPDATE_TIME) {
            m_unk_CC -= WORD_UPDATE_TIME;
            const int activeCount = std::count_if(m_unk_A0.begin(), m_unk_A0.end(), SWordSlot::active);
            if (activeCount < m_unk_B4) {
                std::vector<int> freeSlots;
                for (int i = 0; i < m_unk_A0.size(); ++i) {
                    if (m_unk_A0[i].m_unk_0 == WORD_HIDDEN && i != m_unk_D0)
                        freeSlots.push_back(i);
                }
                int index = freeSlots[random(freeSlots.size())];
                SWordSlot &slot = m_unk_A0[index];
                slot.m_unk_0 = WORD_SHOWN;
                slot.m_unk_4 = 0;
                slot.m_unk_2C = random(100) < m_unk_BC + m_unk_D4 * 10;
                std::deque<int> &words = slot.m_unk_2C ? m_unk_E4 : m_unk_10C;
                slot.m_unk_30 = words.front();
                words.pop_front();
                words.push_back(slot.m_unk_30);
                slot.m_unk_8 = GetWordSlotPos(index);
                slot.m_unk_14 = 0.0f;
                slot.m_unk_48 = getRand(0.9f, 1.1f);
                slot.m_unk_8.X += random(-kRandomOffset.Width, kRandomOffset.Width);
                slot.m_unk_8.Y += random(-kRandomOffset.Height, kRandomOffset.Height);

                Application *application = Application::GetInstance();
                application->m_unk_44 = application->m_unk_4C;
                char text[64];
                GXCharToChar(text, GetText(slot.m_unk_30), false);
                FlashManager::GetInstance()->SetText(slot.m_unk_34, text, true);
                application = Application::GetInstance();
                application->m_unk_44 = application->m_unk_48;

                if (!m_unk_98 && slot.m_unk_2C) {
                    m_unk_9C = index;
                    FlashManager::GetInstance()->SetVisible("hint_text", true, false);
                    FlashManager::GetInstance()->SetPosition("hint_text", static_cast<int>(slot.m_unk_8.X), static_cast<int>(slot.m_unk_8.Y));
                    m_unk_98 = true;
                }
                m_unk_D4 += slot.m_unk_2C ? -1 : 1;
            }
        }

        for (unsigned int i = 0; i < m_unk_A0.size(); ++i) {
            SWordSlot &slot = m_unk_A0[i];
            switch (slot.m_unk_0) {
            case WORD_SHOWN: {
                int duration = slot.m_unk_2C ? m_unk_C0 : m_unk_C4;
                if (slot.m_unk_4 < duration) {
                    slot.m_unk_18 = slot.m_unk_2C ? kColorUseful : kColorWrong;
                    slot.m_unk_18.Alpha = static_cast<int>(LinearUpFlatDown(slot.m_unk_4, 0.0f, 300.0f, 1000.0f, duration + 1000) * 255.0f);
                    slot.m_unk_10 = slot.m_unk_48 * LinearRemap(slot.m_unk_4, 0.0f, duration, 1.0f, 1.3f);
                } else {
                    slot.m_unk_0 = WORD_FADING;
                    SetWordIcon(slot, ICON_NONE);
                    slot.m_unk_4 = 0;
                    slot.m_unk_2D = false;
                    slot.m_unk_48 = slot.m_unk_10;
                }
                slot.m_unk_4 += delta;
                break;
            }
            case WORD_FADING: {
                int duration = slot.m_unk_2C || slot.m_unk_2D ? WORD_FADE_TIME : 0;
                if (slot.m_unk_4 < duration) {
                    if (slot.m_unk_2C && slot.m_unk_2D) {
                        slot.m_unk_18 = kColorSuccess;
                        slot.m_unk_10 = slot.m_unk_48 + 0.3f * LinearUpFlatDown(slot.m_unk_4, 0.0f, duration / 2, duration / 2, duration);
                    } else {
                        slot.m_unk_18.Alpha = IntRemapClamped(slot.m_unk_4, 0, duration, 194, 0);
                        slot.m_unk_10 = LinearRemap(slot.m_unk_4, 0.0f, duration, slot.m_unk_48, 0.0f);
                    }
                } else {
                    if (slot.m_unk_2C && !slot.m_unk_2D)
                        CGameProgress::GetInstance()->m_trophyManager.OnInterrogationMistake();
                    slot.m_unk_0 = WORD_HIDDEN;
                    slot.m_unk_18.Alpha = 0;
                    m_unk_D0 = i;
                }
                slot.m_unk_4 += delta;
                break;
            }
            }

            gameswf::character *element = FlashManager::GetInstance()->FindElement(slot.m_unk_34);
            if (element) {
                if (slot.m_unk_18.Alpha == 0) {
                    element->m_unk_9B = 0;
                } else {
                    element->m_unk_9B = 1;
                    FlashManager *flashManager = FlashManager::GetInstance();
                    const float scaleX = flashManager->m_unk_B4;
                    const float scaleY = flashManager->m_unk_B8;
                    element->set_matrix(gameswf::matrix());
                    gameswf::rect bound;
                    element->get_bound(&bound);

                    gameswf::matrix matrix;
                    Translate(matrix, scaleX * slot.m_unk_8.X * 20.0f, scaleY * slot.m_unk_8.Y * 20.0f);
                    matrix.set_scale_rotation(slot.m_unk_10, slot.m_unk_10, slot.m_unk_14);
                    gameswf::matrix center;
                    Translate(center, (bound.m_unk_4 - bound.m_unk_0) * -0.5f, (bound.m_unk_C - bound.m_unk_8) * -0.5f);
                    matrix.concatenate(center);
                    element->set_matrix(matrix);

                    gameswf::cxform color;
                    color.m_unk_0 = InfiniteToZero(slot.m_unk_18.Red / 255.0f);
                    color.m_unk_8 = InfiniteToZero(slot.m_unk_18.Green / 255.0f);
                    color.m_unk_10 = InfiniteToZero(slot.m_unk_18.Blue / 255.0f);
                    color.m_unk_18 = InfiniteToZero(slot.m_unk_18.Alpha / 255.0f);
                    element->set_cxform(color);
                }
            }

            FlashManager *flashManager = FlashManager::GetInstance();
            const float scaleX = flashManager->m_unk_B4;
            const float scaleY = flashManager->m_unk_B8;
            glitch::core::position2d<int> center(static_cast<int>(slot.m_unk_8.X), static_cast<int>(slot.m_unk_8.Y));
            int width = FlashManager::GetInstance()->GetTextWidth(slot.m_unk_34) * 2;
            int height = FlashManager::GetInstance()->GetTextHeight(slot.m_unk_34) * 2;
            slot.m_unk_1C.UpperLeftCorner.X = static_cast<int>(center.X - static_cast<int>(width / scaleX) / 2 * slot.m_unk_10);
            slot.m_unk_1C.UpperLeftCorner.Y = static_cast<int>(center.Y - static_cast<int>(height / scaleY) / 2 * slot.m_unk_10);
            slot.m_unk_1C.LowerRightCorner.X = static_cast<int>(center.X + static_cast<int>(width / scaleX) / 2 * slot.m_unk_10);
            slot.m_unk_1C.LowerRightCorner.Y = static_cast<int>(center.Y + static_cast<int>(height / scaleY) / 2 * slot.m_unk_10);
        }
        if (m_unk_98)
            UpdateWordsHighlight();

        gameswf::character *counter = FlashManager::GetInstance()->FindElement("txt_counter");
        if (counter) {
            FlashManager *flashManager = FlashManager::GetInstance();
            const float scaleX = flashManager->m_unk_B4;
            const float scaleY = flashManager->m_unk_B8;
            counter->set_matrix(gameswf::matrix());
            gameswf::rect bound;
            counter->get_bound(&bound);

            gameswf::matrix matrix;
            Translate(matrix, static_cast<int>(g_ScreenW * 0.944f) * scaleX * 20.0f, static_cast<int>(g_ScreenH * 0.2f) * scaleY * 20.0f);
            matrix.set_scale_rotation(m_unk_D8, m_unk_D8, 0.0f);
            gameswf::matrix center;
            Translate(center, (bound.m_unk_4 - bound.m_unk_0) * -0.5f, (bound.m_unk_C - bound.m_unk_8) * -0.5f);
            matrix.concatenate(center);
            counter->set_matrix(matrix);
            m_unk_D8 = m_unk_D8 * 0.75f + 0.25f;

            char format[64];
            char text[64];
            GXCharToChar(format, GetText(COUNTER_TEXT_ID), false);
            sprintf(text, format, m_usefulWordsCount, m_unk_B8);
            FlashManager::GetInstance()->SetText("txt_counter", text, false);
        }
        int frame = (m_unk_B0 - m_unk_40) * 120 / m_unk_B0;
        FlashManager::GetInstance()->GotoFrame("time_left", frame, false);
    } else {
        if (m_unk_10 == "button") {
            MinigameArea *area = static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA_ID));
            area->UpdateBadgeButton(m_unk_40, m_unk_24[0]);
            if (completed() || timeout()) {
                stop();
                EvGeneric event(EVENT_MINIGAME_FINISHED);
                GlobalEventManager::GetInstance()->raiseSync(event);
            }
        } else {
            if (m_unk_24[m_unk_1C] >= 0 && m_unk_1C < 2 && m_unk_24[m_unk_1C + 1] >= 0 && m_unk_40 >= m_unk_24[m_unk_1C]) {
                m_unk_40 -= m_unk_24[m_unk_1C];
                ++m_unk_1C;
                setupHud();
            }
            if (completed() || timeout()) {
                stop();
                EvGeneric event(EVENT_MINIGAME_FINISHED);
                GlobalEventManager::GetInstance()->raiseSync(event);
            }
        }
    }
}

bool CMinigameControls::SWordSlot::active(const SWordSlot &slot)
{
    return slot.m_unk_0 != WORD_HIDDEN;
}
