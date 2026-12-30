#include "functions.h"
#include "globals.h"

int gameswf::tu_timer::get_day(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[6];
}

int gameswf::tu_timer::get_hours(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[2];
}

int gameswf::tu_timer::get_seconds(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return *reinterpret_cast<int *>(localtime(&timer));
}

int gameswf::tu_timer::get_year(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[5];
}

int gameswf::tu_timer::get_milli(unsigned long long value)
{
    return 0;
}

int gameswf::tu_timer::get_date(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[3];
}

int gameswf::tu_timer::get_fullyear(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[5] + 0x76c;
}

int gameswf::tu_timer::get_month(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[4];
}

int gameswf::tu_timer::get_minutes(unsigned long long value)
{
    unsigned int timer = static_cast<unsigned int>(value);
    return reinterpret_cast<int *>(localtime(&timer))[1];
}
