#include "game/CUpgradesManager.h"
#include "game/StoreKitConnector.h"
#include "functions.h"
#include "globals.h"

bool CUpgradesManager::CanUseAppstore() const
{
    return StoreKitConnector::CanBuyItems();
}

bool CUpgradesManager::SyncValues(bool enabled, bool enabled2, int &value, int &value2, int &value3, int &value4, int &value5, int &value6, int &value7, int &value8, int &value9, int &value10, int &value11, int &value12, int &value13, int &value14, int &value15, int &value16)
{
    return 0;
}
