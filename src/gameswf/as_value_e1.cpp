#include "gameswf/as_value.h"
#include "functions.h"
#include "globals.h"

void gameswf::as_value::operator^=(int value)
{
    set_double(static_cast<double>(static_cast<int>(to_number()) ^ value));
}

void gameswf::as_value::operator&=(int value)
{
    set_double(static_cast<double>(static_cast<int>(to_number()) & value));
}

void gameswf::as_value::operator|=(int value)
{
    set_double(static_cast<double>(static_cast<int>(to_number()) | value));
}

void gameswf::as_value::operator+=(double value)
{
    set_double(to_number() + value);
}

void gameswf::as_value::operator-=(double value)
{
    set_double(to_number() - value);
}

void gameswf::as_value::operator*=(double value)
{
    set_double(to_number() * value);
}

void gameswf::as_value::operator/=(double value)
{
    set_double(to_number() / value);
}
