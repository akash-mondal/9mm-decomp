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
    : m_unk_0(callback), m_unk_4(first), m_unk_8(second), m_mutex(), m_unk_38(true), m_unk_39(true), m_unk_3C(0.0)
{
    if (!m_unk_0) {
        std::printf("[VOX W%d] Assertion failed (%s:%d): No callback defined, no thread created\n\n", 1, "VoxThread", 0x3e);
    }
    if (!m_unk_0) {
        m_unk_39 = false;
        return;
    }
    char *dst = reinterpret_cast<char *>(&m_unk_44);
    if (name) {
        std::strncpy(dst, name, 63);
        dst[63] = '\0';
    } else {
        std::strcpy(dst, "VoxThread");
    }
    pthread_create(reinterpret_cast<pthread_t *>(&m_unk_84), 0, funcUpdate, this);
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
    bool looping = m_unk_39;
    bool running = m_unk_38;
    m_mutex.Unlock();
    if (!looping) {
        return;
    }
    do {
        double start = _GetTime();
        if (running && m_unk_0) {
            m_unk_0(m_unk_4, m_unk_8);
        }
        double now = _GetTime();
        int work_ms = static_cast<int>((now - start) * 1000.0);
        int since_last_ms = static_cast<int>((start - m_unk_3C) * 1000.0);
        int delay_ms = 66 - since_last_ms - work_ms;
        m_unk_3C = start;
        if (delay_ms > 0) {
            if (delay_ms >= 33) {
                delay_ms = 33;
            }
        } else {
            delay_ms = 1;
        }
        usleep(static_cast<unsigned int>(delay_ms) * 1000u);
        m_mutex.Lock();
        looping = m_unk_39;
        running = m_unk_38;
        m_mutex.Unlock();
    } while (looping);
}

} // namespace vox
