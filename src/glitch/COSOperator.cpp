#include "glitch/COSOperator.h"
#include "functions.h"
#include "globals.h"

extern "C" int OSXCopyFromClipboard(...);

char *glitch::COSOperator::getTextFromClipboard() const
{
    return reinterpret_cast<char *>(OSXCopyFromClipboard());
}

bool glitch::COSOperator::getSystemMemory(unsigned int *values, unsigned int *values2) const
{
    return 0;
}
