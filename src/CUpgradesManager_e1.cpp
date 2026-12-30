#include "game/CUpgradesManager.h"
#include "game/StoreKitConnector.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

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
