#include <time.h>
#include "functions.h"
#include "globals.h"

int gameswf::tu_timer::get_day(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_wday;
}

int gameswf::tu_timer::get_hours(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_hour;
}

int gameswf::tu_timer::get_seconds(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_sec;
}

int gameswf::tu_timer::get_year(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_year;
}

int gameswf::tu_timer::get_milli(unsigned long long value)
{
    return 0;
}

int gameswf::tu_timer::get_date(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_mday;
}

int gameswf::tu_timer::get_fullyear(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_year + 0x76c;
}

int gameswf::tu_timer::get_month(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_mon;
}

int gameswf::tu_timer::get_minutes(unsigned long long value)
{
    const time_t timer = static_cast<time_t>(value);
    return localtime(&timer)->tm_min;
}
