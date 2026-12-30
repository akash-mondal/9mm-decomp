#include "vox/DataObj.h"
#include "functions.h"
#include "globals.h"

int vox::DataObj::GetGroup()
{
    m_unk_14.Lock();
    int number = m_unk_40;
    m_unk_14.Unlock();
    return number;
}

bool vox::DataObj::IsReady()
{
    m_unk_7C.Lock();
    bool ret0;
    ret0 = !((int)(0 != (((int)((int)m_unk_74)) != 0)));
    m_unk_7C.Unlock();
    bool ret1 = (bool)ret0;
    return ret1;
}
