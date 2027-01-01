#ifndef NDEBUG
#define NDEBUG 1
#endif
// tu_timer.cpp	-- by Thatcher Ulrich <tu@tulrich.com>

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Utility/profiling timer.


#include <time.h>
#include <sys/time.h>
#include "base/tu_timer.h"
namespace gameswf {

Uint64 tu_timer::get_ticks()
{
	struct timeval tv;
	gettimeofday(&tv, 0);
	return (Uint64) (tv.tv_sec * 1000) + tv.tv_usec / 1000;
}

Uint64 tu_timer::get_systime()
{
	time_t ltime;
	time(&ltime);
	return ltime;
}

int tu_timer::get_date(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_mday;
}

int tu_timer::get_day(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_wday;
}

int tu_timer::get_hours(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_hour;
}

int tu_timer::get_fullyear(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_year + 1900;
}

int tu_timer::get_year(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_year;
}

int tu_timer::get_month(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_mon;
}

int tu_timer::get_minutes(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_min;
}

int tu_timer::get_seconds(Uint64 t)
{
	time_t ltime = (time_t) t;
	struct tm* gmt = localtime(&ltime);
	return gmt->tm_sec;
}

int tu_timer::get_milli(Uint64 t)
{
	return 0;
}

Uint64 tu_timer::get_time(Uint64 t)
{
	time_t ltime = (time_t) t;
	localtime(&ltime);
	return t * 1000;
}

}
