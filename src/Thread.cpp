#include "game/Thread.h"
#include "functions.h"
#include <errno.h>
#include <signal.h>

extern "C" void XP_DEBUG_OUT(const char *format, ...);
extern void *g_005140f8;

extern "C" void Thread_Destructor(Thread *self);
#pragma redefine_extname Thread_Destructor __ZN6ThreadD1Ev

void Thread::Run()
{
    XP_DEBUG_OUT("PthredSelf: %d\n", pthread_self());
    while (!m_unk_8)
        Kernel();
}

int Thread::Start()
{
    if (Prepare() < 0)
        return -1;

    m_unk_8 = false;
    void *(*startRoutine)(void *) = reinterpret_cast<void *(*)(void *)>(threadfun);
    return pthread_create(&m_unk_4, 0, startRoutine, this) == 0 ? 0 : -1;
}

int Thread::Stop()
{
    if (m_unk_8)
        return 0;

    m_unk_8 = true;
    int result = pthread_kill(m_unk_4, 0);
    if (result != ESRCH && result != EINVAL) {
        void *threadResult = 0;
        if (pthread_join(m_unk_4, &threadResult) != 0) {
            Finish();
            return -1;
        }
    }

    Finish();
    return 0;
}

extern "C" void Thread_Destructor(Thread *self)
{
    void *vtable = reinterpret_cast<char *>(g_005140f8) + 8;
    __builtin_memcpy(self, &vtable, sizeof(vtable));
}

void threadfun(void *arg)
{
    static_cast<Thread *>(arg)->Run();
    pthread_exit(reinterpret_cast<void *>(1));
}

