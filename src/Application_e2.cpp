#include "game/Application.h"
#include "functions.h"
#include "globals.h"

bool Application::Save(const char *text)
{
    return SaveCheckPoint();
}
