#include "game/IComponentEventListener.h"
#include "functions.h"
#include "globals.h"

int IComponentEventListener::GetType() const
{
    return -1;
}

void IComponentEventListener::OnEvent(int value, const void *data)
{
}
