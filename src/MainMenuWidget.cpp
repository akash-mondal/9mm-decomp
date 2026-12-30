#include "game/MainMenuWidget.h"
#include "gameswf/edit_text_character.h"

MainMenuWidget::MainMenuWidget()
    : MenuWidget("widgetMM")
{
    m_unk_12 = true;
}

void MainMenuWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;
    if (m_unk_12) {
        m_renderFX->PlayAnim(m_character, "fade_in", 0);
        m_unk_12 = false;
    }
}

void MainMenuWidget::OnEvent(RenderFX::Event &)
{
}

MainMenuWidget::~MainMenuWidget()
{
}
