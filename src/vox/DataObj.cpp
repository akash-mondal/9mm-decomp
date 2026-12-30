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
