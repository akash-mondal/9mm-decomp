#include "Menus/IgmDisplay.h"
#include "game/FlashButton.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButtonCopSt.h"

namespace Menus {

enum
{
    MENU_KEY_BACK = 11,
    EVENT_BACK = 20,
    EVENT_BRIGHTNESS = 27,
    EVENT_FULLSCREEN = 28,
    STRING_BACK = 84,
    SLIDER_TEXT_BRIGHTNESS = 84,
    STRING_FULLSCREEN_ON = 1352,
    STRING_FULLSCREEN_OFF = 1353
};

IgmDisplay::IgmDisplay()
    : MenuState("IgmDisplay")
{
    m_unk_90.push_back(MENU_KEY_BACK);

    m_flashSliderCopSt = new FlashSliderCopSt("btn_brightness_slider", "btn_brightness_slider_bg", "txt_brightness",
                                              EVENT_BRIGHTNESS, 0, SLIDER_TEXT_BRIGHTNESS);
    m_unk_5C.push_back(m_flashSliderCopSt);

    m_flashSwitchButtonCopSt = new FlashSwitchButtonCopSt(false, EVENT_FULLSCREEN, "btn_fullscreen_switchon", "btn_fullscreen_switchoff",
                                                          "btn_fullscreen_switch_bg", "txt_fullscreen",
                                                          STRING_FULLSCREEN_ON, STRING_FULLSCREEN_OFF, false);
    m_unk_5C.push_back(m_flashSwitchButtonCopSt);

    m_flashButton = new FlashButton("btn_igmback", EVENT_BACK, "txt_back", STRING_BACK, false, false);
    m_unk_5C.push_back(m_flashButton);
}

}
