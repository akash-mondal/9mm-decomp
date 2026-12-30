#include "glitch/ps/PSConstants.h"
#include "game/GameObjectState.h"
#include "game/IdleState.h"
#include "Structs/IdleState.h"

GameObjectState::GameObjectState(StateAutomat &automat, const Structs::GameObjectState &state, CGameObject *gameObject)
    : StateAutomat::State(automat, state), m_gameObject(gameObject)
{
}

IdleState::IdleState(StateAutomat &automat, const Structs::IdleState &state, CGameObject *gameObject)
    : GameObjectState(automat, state, gameObject)
{
}

void IdleState::FreeData()
{
    GameObjectState::FreeData();
}

IdleState::~IdleState()
{
}

GameObjectState::~GameObjectState()
{
}

void GameObjectState::FreeData()
{
    StateAutomat::State::FreeData();
}
