// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxThread.h"
#include "functions.h"
#include "globals.h"
#include <cstdio>
#include <cstring>
#include <pthread.h>
#include <unistd.h>

namespace vox {

void *funcUpdate(void *self)
{
    static_cast<VoxThread *>(self)->_Update();
    return 0;
}

VoxThread::VoxThread(void (*callback)(void *, void *), void *first, void *second, const char *name)
    : m_unk_0(callback), m_unk_4(first), m_unk_8(second)
{
    m_unk_38 = true;
    m_unk_39 = true;
    m_unk_3C = 0.0;
    if (m_unk_0 == 0) {
        printf("[VOX W%d] Assertion failed (%s:%d): No callback defined, no thread created\n", 1, __FUNCTION__, 62);
        if (m_unk_0 == 0) {
            m_unk_39 = false;
            return;
        }
    }
    if (name != 0) {
        strncpy((char *)&m_unk_44, name, 63);
        m_unk_83 = false;
    } else {
        strcpy((char *)&m_unk_44, "VoxThread");
    }
    if (pthread_create((pthread_t *)&m_unk_84, 0, funcUpdate, this)) {
        printf("[VOX W%d] Error in Creating thread\n\n", 1, 0);
    }
}

VoxThread::~VoxThread()
{
    Stop();
}

void VoxThread::Stop()
{
    m_mutex.Lock();
    m_unk_38 = false;
    m_unk_39 = false;
    m_mutex.Unlock();
    pthread_join(reinterpret_cast<pthread_t>(m_unk_84), 0);
}

void VoxThread::_Update()
{
    m_mutex.Lock();
    bool running = m_unk_38;
    bool looping = m_unk_39;
    m_mutex.Unlock();
    while (looping) {
        double start = _GetTime();
        if (running) {
            m_unk_0(m_unk_4, m_unk_8);
        }
        double now = _GetTime();
        int since_last_ms = static_cast<int>((start - m_unk_3C) * 1000.0);
        int work_ms = static_cast<int>((now - start) * 1000.0);
        int delay_ms = 200 - since_last_ms - work_ms;
        m_unk_3C = start;
        int wait_ms = 1;
        if (delay_ms > 0) {
            wait_ms = 100;
            if (delay_ms <= 100) {
                wait_ms = delay_ms;
            }
        }
        usleep(static_cast<unsigned int>(wait_ms) * 1000u);
        m_mutex.Lock();
        running = m_unk_38;
        looping = m_unk_39;
        m_mutex.Unlock();
    }
}

} // namespace vox
