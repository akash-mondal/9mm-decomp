#include "game/IdleState.h"
#include "functions.h"
#include "globals.h"

void IdleState::FreeData()
{
    StateAutomat::State::FreeData();
}

IdleState::~IdleState()
{
}
