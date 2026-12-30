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

wchar_t *glitch::COSOperator::getOperationSystemVersion() const
{
    return const_cast<wchar_t *>(m_operationSystemVersion.c_str());
}

glitch::COSOperator::~COSOperator()
{
}
