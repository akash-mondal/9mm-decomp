#include "gameswf/as_netconnection.h"
#include "functions.h"
#include "globals.h"

gameswf::as_netconnection::~as_netconnection()
{
}

bool gameswf::as_netconnection::is(int value) const
{
    if (value == 0x1d) {
        return true;
    }
    return !value;
}
