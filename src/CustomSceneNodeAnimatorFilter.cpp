#include "game/CustomSceneNodeAnimatorFilter.h"

CustomSceneNodeAnimatorFilter::~CustomSceneNodeAnimatorFilter()
{
    if (m_unk_8 != 0)
    {
        delete[] m_unk_8;
        m_unk_8 = 0;
    }
}
