// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxThread.h"
#include "functions.h"
#include "globals.h"
#include <cstring>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>

extern "C" double GetTime();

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
    pthread_t handle;
    if (pthread_create(&handle, 0, funcUpdate, this) == 0) {
        m_unk_84 = reinterpret_cast<int>(handle);
        int policy = 0;
        sched_param param;
        pthread_getschedparam(handle, &policy, &param);
        int pmin = sched_get_priority_min(policy);
        int pmax = sched_get_priority_max(policy);
        if (pmax > 30) {
            pmax = (pmin < 31) ? 31 : pmin;
        }
        sched_param setp;
        setp.sched_priority = pmax;
        pthread_setschedparam(handle, policy, &setp);
        pthread_getschedparam(handle, &policy, &param);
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
        double start = GetTime();
        if (running && m_unk_0) {
            m_unk_0(m_unk_4, m_unk_8);
        }
        double now = GetTime();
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
