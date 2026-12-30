#include "game/FlashMultiTextButton.h"
#include "functions.h"
#include "globals.h"

FlashMultiTextButton::~FlashMultiTextButton()
{
}

int FlashMultiTextButton::GetContentIndex()
{
    return m_contentIndex;
}

void FlashMultiTextButton::SetDesiredIndex(int value)
{
    if (0 <= value && static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_94.end()) - reinterpret_cast<int>(&*m_unk_94.begin())) >> 2)) {
        m_unk_90 = value;
        UpdateButton(0);
    }
}
