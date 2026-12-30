#include "game/FlashCharacter.h"
#include "functions.h"
#include "globals.h"

bool FlashCharacter::initialized() const
{
    return m_myMenuFX != 0;
}
