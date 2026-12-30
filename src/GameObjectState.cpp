#include "game/GameObjectState.h"
#include "Structs/GameObjectState.h"
#include "game/IdleState.h"
#include "functions.h"
#include "globals.h"



GameObjectState::GameObjectState(StateAutomat& automat, const Structs::GameObjectState& state, CGameObject* gameObject)
    : StateAutomat::State(automat, state), m_gameObject(gameObject)
{
}

void IdleState::FreeData()
{
    StateAutomat::State::FreeData();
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
