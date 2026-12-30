#include "game/MenuFX.h"

MenuFX::State::~State()
{
}

bool MenuFX::State::CanHandleEvent(RenderFX::Event &event)
{
    return true;
}

void MenuFX::State::OnFSCommand(const char *command, const char *args)
{
}

void MenuFX::State::OnEvent(RenderFX::Event &event)
{
}

void MenuFX::State::UpdateBackground(int time)
{
    UpdateBackground();
}

void MenuFX::State::UpdateBackground()
{
}

void MenuFX::State::Update(int time)
{
    Update();
}

void MenuFX::State::Update()
{
}

void MenuFX::State::LostFocus()
{
}

void MenuFX::State::GotFocus()
{
}

void MenuFX::State::Hide()
{
}

void MenuFX::State::Show()
{
}

void MenuFX::State::Create()
{
}
