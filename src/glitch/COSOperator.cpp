// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", altered.
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/COSOperator.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

// from sys/sysctl.h and sys/time.h
struct clockinfo {
	int hz;
	int tick;
	int tickadj;
	int stathz;
	int profhz;
};
extern "C" int sysctlbyname(const char *name, void *oldValue, size_t *oldSize, void *newValue, size_t newSize);

extern "C" char *OSXCopyFromClipboard();
extern "C" void OSXCopyToClipboard(const char *text);

namespace glitch {

// constructor
COSOperator::COSOperator(const char *osVersion)
{
	m_operationSystemVersion = core::stringc2stringw(osVersion);
}

// destructor
COSOperator::~COSOperator()
{
}

//! copies text to the clipboard
void COSOperator::copyToClipboard(const char *text) const
{
	if (strlen(text) == 0)
		return;

	OSXCopyToClipboard(text);
}

//! gets text from the clipboard
char *COSOperator::getTextFromClipboard() const
{
	return OSXCopyFromClipboard();
}

bool COSOperator::getProcessorSpeedMHz(unsigned int *MHz) const
{
	struct clockinfo CpuClock;
	size_t Size = sizeof(clockinfo);

	if (!sysctlbyname("kern.clockrate", &CpuClock, &Size, NULL, 0))
		return false;
	else if (MHz)
		*MHz = CpuClock.hz;
	return true;
}

const wchar_t *COSOperator::getOperationSystemVersion() const
{
	return m_operationSystemVersion.c_str();
}

bool COSOperator::getSystemMemory(unsigned int *Total, unsigned int *Avail) const
{
	return false;
}

} // end namespace
