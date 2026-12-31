#include "glitch/ps/PSConstants.h"
#include "glitch/COSOperator.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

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
COSOperator::~COSOperator()
{
}
}

namespace glitch {
void COSOperator::copyToClipboard(const char *text) const
{
	if (strlen(text) == 0)
		return;

	OSXCopyToClipboard(text);
}
}

namespace glitch {
char *COSOperator::getTextFromClipboard() const
{
	return OSXCopyFromClipboard();
}
}

namespace glitch {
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
}

namespace glitch {
const wchar_t *COSOperator::getOperationSystemVersion() const
{
	return m_operationSystemVersion.c_str();
}
}

namespace glitch {
bool COSOperator::getSystemMemory(unsigned int *Total, unsigned int *Avail) const
{
	return false;
}
}

// place unknown
namespace glitch {
COSOperator::COSOperator(const char *osVersion)
{
	m_operationSystemVersion = core::stringc2stringw(osVersion);
}
}
