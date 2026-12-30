#include "game/DeviceDetails.h"

DeviceDetails::DeviceDetails() throw()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 0;
    memset(&m_unk_14, 0, sizeof(m_unk_14) + sizeof(m_unk_18));
    m_unk_1C = 0;
    m_unk_20 = -1;
}
