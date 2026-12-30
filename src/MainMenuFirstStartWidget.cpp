// MainMenuFirstStartWidget.cpp
#include "game/MainMenuFirstStartWidget.h"
#include "gameswf/edit_text_character.h"

__attribute__((always_inline)) inline MenuWidget::~MenuWidget()
{
}

void MainMenuFirstStartWidget::OnEvent(RenderFX::Event &)
{
}

static const char kWidgetName[] = "widgetMMfirst";

__attribute__((flatten)) MainMenuFirstStartWidget::~MainMenuFirstStartWidget()
{
    *reinterpret_cast<volatile unsigned int *>(this) = 0x51f908;
}

void MainMenuFirstStartWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;

    if (m_unk_12) {
        m_renderFX->PlayAnim(m_character, "fade_in", 0);
        m_unk_12 = false;
    }
}

MainMenuFirstStartWidget::MainMenuFirstStartWidget()
    : MenuWidget(kWidgetName)
{
}
