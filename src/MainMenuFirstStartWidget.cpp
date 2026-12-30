// MainMenuFirstStartWidget.cpp
#include "game/MainMenuFirstStartWidget.h"
#include "gameswf/edit_text_character.h"

void MainMenuFirstStartWidget::OnEvent(RenderFX::Event &)
{
}

MainMenuFirstStartWidget::~MainMenuFirstStartWidget()
{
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
    : MenuWidget("widgetMMfirst")
{
    m_unk_12 = true;
}
