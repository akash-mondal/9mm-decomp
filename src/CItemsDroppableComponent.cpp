#include "glitch/ps/PSConstants.h"
#include "game/CComponentItemsDroppable.h"
#include "game/CContainerItemsToDrop.h"
#include "game/CMemoryStream.h"
#include "game/CItemsDroppableComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CSoldierAIComponent.h"
#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/DroppableItemsManager.h"
#include "glitch/core/vector3d.h"

int random(int, int);
int getRand(int, int);

void CContainerItemsToDrop::Load(CMemoryStream* stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
}

void CItemsDroppableComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentItemsDroppable = new CComponentItemsDroppable;
        m_componentItemsDroppable->Load(stream);
    } else {
        m_componentItemsDroppable =
            static_cast<CComponentItemsDroppable *>(m_unk_8);
    }

    if (m_componentItemsDroppable == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/ItemsDroppableComponent.cpp");
    }
}

CComponentItemsDroppable::~CComponentItemsDroppable()
{
}

void CItemsDroppableComponent::Enable(bool enabled)
{
    IComponent::m_unk_D = enabled;
}

int CItemsDroppableComponent::GetType() const
{
    return 0x37;
}

void CItemsDroppableComponent::DropItems()
{
    if (m_gameObject->GetComponent(0x2f) != NULL)
        return;

    if (!m_componentItemsDroppable->m_unk_4) {
        int itemId = reinterpret_cast<DroppableItemsManager *>(
            &CLevel::GetLevel()->m_unk_234)->GetRandomDroppableObjectID();
        if (itemId == 0 || itemId == -3)
            return;

        if (itemId == -2) {
            CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(
                m_gameObject->GetComponent(0x2d));
            if (soldier == NULL)
                return;
            CWeaponComponent *weapon = soldier->m_weaponComponent;
            if (weapon == NULL)
                return;
            itemId = weapon->m_componentWeapon->m_unk_60;
        } else if (itemId == -1) {
            CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(
                m_gameObject->GetComponent(0x2d));
            if (soldier == NULL)
                return;
            CWeaponComponent *weapon = soldier->m_weaponComponent;
            if (weapon == NULL)
                return;
            itemId = weapon->m_componentWeapon->m_unk_64;
        }

        DropItem(itemId);
        return;
    }

    if (m_componentItemsDroppable->m_unk_8.empty())
        return;

    int randomValue = getRand(
        0, m_componentItemsDroppable->m_unk_8.back().m_unk_0);
    std::vector<CContainerItemsToDrop>::iterator item =
        m_componentItemsDroppable->m_unk_8.begin();
    while (item != m_componentItemsDroppable->m_unk_8.end()) {
        if (randomValue <= item->m_unk_0)
            DropItem(item->m_unk_4);
        ++item;
    }
}

void CComponentItemsDroppable::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';

    int count = stream->ReadInt();
    m_unk_8.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_8.push_back(CContainerItemsToDrop());
        m_unk_8.back().Load(stream);
    }
}

CItemsDroppableComponent::~CItemsDroppableComponent()
{
    if (m_componentItemsDroppable != NULL &&
        m_componentItemsDroppable != m_unk_8) {
        delete m_componentItemsDroppable;
        m_componentItemsDroppable = NULL;
    }
}

void CItemsDroppableComponent::DropItem(int itemId) const
{
    if (m_gameObject->GetComponent(0x2f) != NULL)
        return;

    CGameObject *object =
        CLevel::GetLevel()->GetElementById(itemId, true, false);
    if (object == NULL)
        return;

    object->Init(NULL);
    object->SetPosition(m_gameObject->m_unk_58);

    glitch::core::vector3df rotation(
        0.0f, 0.0f, static_cast<float>(random(0, 0x168)));
    object->SetRotation(rotation);
}

void CItemsDroppableComponent::Update(int)
{
}

void CItemsDroppableComponent::ResetComponent()
{
}

void CItemsDroppableComponent::ReInit()
{
}

void CItemsDroppableComponent::Init()
{
}

// place unknown
CItemsDroppableComponent::CItemsDroppableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}
