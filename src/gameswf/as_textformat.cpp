#include "gameswf/as_textformat.h"
#include "functions.h"
#include "globals.h"

gameswf::as_textformat::~as_textformat()
{
}

bool gameswf::as_textformat::is(int value) const
{
    if (value == 0x23) {
        return true;
    }
    return !value;
}
