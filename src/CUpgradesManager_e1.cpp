#include "game/CUpgradesManager.h"
#include "game/StoreKitConnector.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"
#include "game/CGameSettings.h"

bool CUpgradesManager::CanUseAppstore() const
{
    return StoreKitConnector::CanBuyItems();
}

bool CUpgradesManager::SyncValues(bool enabled, bool enabled2, int &value, int &value2, int &value3, int &value4, int &value5, int &value6, int &value7, int &value8, int &value9, int &value10, int &value11, int &value12, int &value13, int &value14, int &value15, int &value16)
{
    return 0;
}

void CUpgradesManager::MoneyBuyingFailiure(int value)
{
    Menus::ShowTransactionFailedMessage(value);
}

int CUpgradesManager::GetAchievementReward()
{
    return 0x14;
}

void CUpgradesManager::BuyGameMoney(int value)
{
    if (!StoreKitConnector::BuyItem(value)) {
        Menus::ShowTransactionFailedMessage(0);
    }
}

void CUpgradesManager::Save(CMemoryStream &memoryStream)
{
    memoryStream.WriteInt(m_unk_0);
    memoryStream.WriteInt(m_unk_4);
    m_armorManager->Save(memoryStream);
    m_bulletsManager->Save(memoryStream);
    memoryStream.WriteData(m_unk_10, 0x2d);
}

void CUpgradesManager::Load(CMemoryStream &memoryStream)
{
    m_unk_0 = memoryStream.ReadInt();
    m_unk_4 = memoryStream.ReadInt();
    m_armorManager->Load(memoryStream);
    m_bulletsManager->Load(memoryStream);
    memoryStream.ReadData(m_unk_10, 0x2d);
    m_unk_3D = 0;
}

bool CUpgradesManager::IsUnlockAvailable(int value, int value2, bool enabled) const
{
    if (static_cast<unsigned int>(value) >= 0x45) printf("assert %s failed(%d) %s\n", "eUnlockID >= 0 && eUnlockID < E_ITEM_ID_COUNT", 0x62c, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp");
    int number = 0;
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (0x1e <= value) {
        if (!CGameSettings::Singleton) printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
        number = 1;
        if (!(*gameSettings)->m_unk_5C) number = *reinterpret_cast<int *>(0x477e00 + value * 4) <= value2;
    }
    return number;
}
