#include "game/Comms.h"
#include "functions.h"
#include "globals.h"

bool Comms::IsBTDeviceMismatch()
{
    return 1;
}

bool Comms::IsBluetoothDisconnected()
{
    return 1;
}

void Comms::CleanBT()
{
}

bool Comms::IsBTDeviceConnected()
{
    return 1;
}

bool Comms::IsDiscoveryCanceled()
{
    return 0;
}

void Comms::ResetQueue()
{
    *reinterpret_cast<unsigned int *>(&m_unk_43534[0x604]) = 0;
    *reinterpret_cast<unsigned int *>(&m_unk_43534[0x600]) = 0;
}

bool Comms::IsDeviceConnected(int value)
{
    if (static_cast<unsigned int>(value) <= 0x1d) {
        return m_unk_D4[value] == 2;
    }
    return 0;
}

int Comms::GetDeviceIdxFromMenu(int value)
{
    int i = 0;
    int i2 = 0;
    while (i2 != 0x1e) {
        if (m_unk_D4[i2]) {
            if (i == value) {
                return i2;
            }
            i += 1;
        }
        i2 += 1;
    }
    return -1;
}
