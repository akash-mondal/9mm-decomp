#include "game/GLXPlayerSocket.h"
#include "functions.h"
#include "globals.h"

bool GLXPlayerSocket::IsInProgress()
{
    unsigned int number = m_unk_4;
    if (number != 0 && number != 7 && number != 8) {
        return number != 6;
    }
    return 0;
}
