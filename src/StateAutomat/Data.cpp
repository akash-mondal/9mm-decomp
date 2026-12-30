#include "game/StateAutomat.h"
#include "Structs/SA_State.h"

StateAutomat::Data::~Data()
{
    for (int i = 0; i < m_unk_0; ++i)
    {
        Structs::SA_State *state =
            reinterpret_cast<Structs::SA_State *>(m_unk_4[i]);
        if (state)
            delete state;
    }

    delete[] m_unk_4;
}
