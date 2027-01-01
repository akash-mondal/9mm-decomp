// glitch/core/ProcessBufferHeap.cpp
// Memory for buffers of short life: a stack of blocks. The size of a block, in words, stands before and behind it, negative when it is free.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "glitch/ps/PSConstants.h"
#include "glitch/CLogger.h"
#include "glitch/core/SAllocator.h"
#include "glitch/os/Printer.h"
#include <stdio.h>

namespace glitch {
int registerInitStep(void (*step)(bool));
}

namespace glitch { namespace core {

namespace {

const int DEFAULT_SIZE = 256 * 1024;

class CProcessBufferHeap {
public:
    enum E_RESULT { OK, STILL_USED, OUT_OF_MEMORY };

    explicit CProcessBufferHeap(int size) : m_begin(0), m_end(0), m_top(0), m_defaultSize(size), m_isExcessEnabled(true) { setSize(size, false); }
    ~CProcessBufferHeap()
    {
        if (setSize(0, false) == STILL_USED) {
            os::Printer::log("Freeing process buffer heap would fail due to the following allocated blocks:", ELOGL_3);
            dump(os::Printer::Logger, ELOGL_3);
            freeMemory();
        }
    }

    void freeMemory()
    {
        if (m_begin != reinterpret_cast<int *>(sizeof(int)))
            delete[] (m_begin - 1);
    }

    E_RESULT setSize(int bytes, bool isForced);
    int dump(ILogger *logger, ELOG_LEVEL level) const;

    int *m_begin;
    int *m_end;
    int *m_top;
    int m_defaultSize;
    bool m_isExcessEnabled;
};

CProcessBufferHeap ProcessBufferHeap(0);

void processBufferHeapInit(bool isStart)
{
    if (isStart) {
        ProcessBufferHeap.setSize(DEFAULT_SIZE, false);
    } else if (ProcessBufferHeap.setSize(0, false) == CProcessBufferHeap::STILL_USED) {
        os::Printer::log("Freeing process buffer heap would fail due to the following allocated blocks:", ELOGL_3);
        ProcessBufferHeap.dump(os::Printer::Logger, ELOGL_3);
        os::Printer::log("Freeing anyways (at Glitch exit)", ELOGL_3);
        ProcessBufferHeap.setSize(0, true);
    }
}

int processBufferHeapInitDummy = registerInitStep(processBufferHeapInit);

int CProcessBufferHeap::dump(ILogger *logger, ELOG_LEVEL level) const
{
    char text[1024];
    int count = 0;
    for (int *block = m_begin; block != m_top;) {
        int size = *block;
        if (size > 0) {
            sprintf(text, "0x%08lx: %8d", reinterpret_cast<unsigned long>(block + 1), static_cast<int>(size * sizeof(int) - 2 * sizeof(int)));
            if (logger)
                logger->log(text, level);
            ++count;
        } else {
            size = -size;
        }
        block += size;
    }
    return count;
}

}

void *allocProcessBuffer(int bytes)
{
    CProcessBufferHeap &heap = ProcessBufferHeap;
    if (!heap.m_begin)
        heap.setSize(heap.m_defaultSize, false);

    const int size = (bytes + sizeof(int) - 1) / sizeof(int) + 2;
    int *block = heap.m_top;
    if (size <= heap.m_end - block) {
        block[0] = size;
        heap.m_top += size;
        heap.m_top[-1] = size;
        return block + 1;
    }
    if (!heap.m_isExcessEnabled)
        return 0;
    return new char[bytes];
}

namespace {

CProcessBufferHeap::E_RESULT CProcessBufferHeap::setSize(int bytes, bool isForced)
{
    const unsigned int size = (bytes + sizeof(int) - 1) / sizeof(int);
    if (m_begin) {
        if (m_end - m_begin == static_cast<int>(size))
            return OK;
        if (m_begin < m_top && !isForced)
            return STILL_USED;
        freeMemory();
        m_top = 0;
        m_end = 0;
        m_begin = 0;
    }
    if (size) {
        m_begin = reinterpret_cast<int *>(new char[size * sizeof(int) + sizeof(int)]);
        if (!m_begin)
            return OUT_OF_MEMORY;
        // a used block in front of the first one, so that nothing is joined with it
        *m_begin = 0;
        ++m_begin;
        m_top = m_begin;
        m_end = m_begin + size;
    }
    return OK;
}

inline void markAsFree(int *block, int size)
{
    block[0] = size;
    block[-size - 1] = size;
}

}

void releaseProcessBuffer(void *buffer)
{
    CProcessBufferHeap &heap = ProcessBufferHeap;
    if (buffer < heap.m_begin || buffer >= heap.m_end) {
        delete[] static_cast<char *>(buffer);
        return;
    }

    int *block = static_cast<int *>(buffer) - 1;
    int size = -block[0];
    markAsFree(block, size);
    if (heap.m_top[-1] < 0) {
        heap.m_top += heap.m_top[-1];
        if (heap.m_top[-1] < 0)
            heap.m_top += heap.m_top[-1];
        return;
    }
    const int previous = block[-1];
    if (previous < 0) {
        size += previous;
        block += previous;
        markAsFree(block, size);
    }
    const int next = block[-size];
    if (next < 0) {
        size += next;
        markAsFree(block, size);
    }
}

void setProcessBufferHeapExcessEnabled(bool isEnabled)
{
    ProcessBufferHeap.m_isExcessEnabled = isEnabled;
}

bool isProcessBufferHeapExcessEnabled()
{
    return ProcessBufferHeap.m_isExcessEnabled;
}

}}
