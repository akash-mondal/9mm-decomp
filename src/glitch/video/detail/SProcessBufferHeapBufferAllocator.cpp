#include "glitch/video/detail/SProcessBufferHeapBufferAllocator.h"
#include "glitch/collada/SMesh.h"
#include "functions.h"
#include "globals.h"

glitch::video::detail::SProcessBufferHeapBufferAllocator *glitch::video::detail::SProcessBufferHeapBufferAllocator::allocate(unsigned int value) const
{
    glitch::collada::SMesh *a_mesh = glitch::core::allocProcessBuffer(value);
    m_buffer->reset(value, a_mesh, 0);
    return this;
}
