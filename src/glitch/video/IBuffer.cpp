#include "glitch/video/IBuffer.h"
#include "functions.h"
#include "globals.h"

glitch::video::IBuffer::~IBuffer()
{
    reset(0, 0, 1);
}

void glitch::video::IBuffer::unmap() const
{
    unsigned char count = m_unk_13 & 0x1f;
    if (count > 1) {
        const_cast<unsigned char &>(m_unk_13) = static_cast<unsigned char>((count - 1) | (m_unk_13 & 0xe0));
        return;
    }
    if (m_unk_12 & 0x20) {
        unmapImpl();
    }
    const_cast<unsigned char &>(m_unk_13) = 0;
}

void glitch::video::IBuffer::bind(bool flag)
{
    if (m_unk_12 & 8) {
        if (!(m_unk_12 & 2))
            return;
    }
    if (m_unk_11 != 4)
        bindImpl(flag);
}
