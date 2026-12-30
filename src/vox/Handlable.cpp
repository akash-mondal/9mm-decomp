#include "vox/Handlable.h"
#include "vox/Mutex.h"
#include "functions.h"
#include "globals.h"

void vox::Handlable::Retain()
{
    reinterpret_cast<vox::Mutex *>(&this[1])->Lock();
    m_unk_C = m_unk_C + 1;
    reinterpret_cast<vox::Mutex *>(&this[1])->Unlock();
}

void vox::Handlable::Release()
{
    reinterpret_cast<vox::Mutex *>(&this[1])->Lock();
    if (m_unk_C >= 1) {
        m_unk_C = m_unk_C - 1;
    }
    reinterpret_cast<vox::Mutex *>(&this[1])->Unlock();
}
