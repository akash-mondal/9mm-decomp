#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "functions.h"
#include "globals.h"

glitch::core::SScopedEnableProcessBufferHeapExcess::SScopedEnableProcessBufferHeapExcess(bool enabled)
{
    m_unk_0 = glitch::core::isProcessBufferHeapExcessEnabled();
    glitch::core::setProcessBufferHeapExcessEnabled(enabled);
}
