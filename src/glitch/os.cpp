// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", altered.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/CLogger.h"
#include "glitch/core/math.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Randomizer.h"
#include "glitch/os/Timer.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstdarg>
#include <sys/time.h>

namespace glitch { namespace os {

CLogger *Printer::Logger = 0;

int Randomizer::Seed = 0x0f0f0f0f;

float Timer::VirtualTimerSpeed = 1.0f;
int Timer::VirtualTimerStopCounter = 0;
unsigned int Timer::LastVirtualTime = 0;
unsigned int Timer::StartRealTime = 0;
unsigned int Timer::StaticTime = 0;
int Timer::TickCount = 0;

void Timer::startTimer()
{
	++VirtualTimerStopCounter;

	if (!isStopped())
	{
		setTime(LastVirtualTime);
	}
}

void Timer::setSpeed(float speed)
{
	setTime(getTime());

	VirtualTimerSpeed = speed;
	if (VirtualTimerSpeed < 0.0f)
		VirtualTimerSpeed = 0.0f;
}

void Timer::initTimer()
{
	StaticTime = getRealTime();
	StartRealTime = StaticTime;
}

void Timer::stopTimer()
{
	if (!isStopped())
	{
		// stop the virtual timer
		LastVirtualTime = getTime();
	}

	--VirtualTimerStopCounter;
}

void Timer::tick()
{
	StaticTime = getRealTime();
	++TickCount;
}

void Timer::setTime(unsigned int time)
{
	StaticTime = getRealTime();
	LastVirtualTime = time;
	StartRealTime = StaticTime;
}

unsigned int Timer::getRealTime()
{
	timeval tv;
	gettimeofday(&tv, 0);
	return static_cast<unsigned int>(tv.tv_sec * 1000) + tv.tv_usec / 1000;
}

void Printer::logf(ELOG_LEVEL level, const char *format, ...)
{
	if (!Logger)
		return;

	va_list arguments;
	va_start(arguments, format);
	Logger->logf(level, format, arguments);
	va_end(arguments);
}

bool Timer::isStopped()
{
	return VirtualTimerStopCounter != 0;
}

float Timer::getSpeed()
{
	return VirtualTimerSpeed;
}

unsigned int Timer::getTime()
{
	if (isStopped())
		return LastVirtualTime;

	return LastVirtualTime + (unsigned int)((StaticTime - StartRealTime) * VirtualTimerSpeed);
}

int Randomizer::rand()
{
	const int m = 2147483399; // a non-Mersenne prime
	const int a = 40692;      // another spectral success story
	const int q = m / a;
	const int r = m % a;      // again less than q

	Seed = a * (Seed % q) - r * (Seed / q);
	if (Seed < 0)
		Seed += m;

	return Seed;
}

ELOG_LEVEL Printer::getLogLevel()
{
	return Logger ? Logger->getLogLevel() : ELOGL_4;
}

void Printer::setLogLevel(ELOG_LEVEL level)
{
	if (Logger)
		Logger->setLogLevel(level);
}

void Printer::log(const char *message, const char *hint, ELOG_LEVEL level)
{
	if (Logger)
		Logger->log(message, hint, level);
}

void Printer::log(const char *message, ELOG_LEVEL level)
{
	if (Logger)
		Logger->log(message, level);
}

}}
