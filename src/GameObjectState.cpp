#include "game/GameObjectState.h"
#include "Structs/GameObjectState.h"

void GameObjectState::FreeData()
{
    StateAutomat::State::FreeData();
}

GameObjectState::~GameObjectState()
{
}

GameObjectState::GameObjectState(StateAutomat& automat, const Structs::GameObjectState& state, CGameObject* gameObject)
    : StateAutomat::State(automat, state)
{
    m_gameObject = gameObject;
}
