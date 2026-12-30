#include "glitch/video/detail/SProcessBufferHeapBufferAllocator.h"
#include "functions.h"
#include "globals.h"

glitch::video::detail::SProcessBufferHeapBufferAllocator *glitch::video::detail::SProcessBufferHeapBufferAllocator::allocate(unsigned int value) const
{
    void *buffer = glitch::core::allocProcessBuffer(value);
    m_buffer->reset(value, buffer, 0);
    return this;
}
