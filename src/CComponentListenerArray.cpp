#include "game/CComponentListenerArray.h"
#include "game/IComponentEventListener.h"

static const std::bitset<128ul> kEmptyComponentTypes;

CComponentListenerArray::CComponentListenerArray() throw()
    : m_unk_20(kEmptyComponentTypes)
    , m_unk_30(0)
{
}

void CComponentListenerArray::AddComponent(IComponentEventListener *component)
{
    if (m_unk_30 > 7) {
        printf("assert %s failed(%d) %s\n", "0 && \"\"", 37, "../../src/Gameplay/Core/Components/ComponentListenerArray.h");
        return;
    }

    if (!m_unk_20.test(component->GetType())) {
        int index = m_unk_30;
        pad_0[index] = component;
        m_unk_30 = index + 1;
        m_unk_20.set(component->GetType(), true);
    }
}

void CComponentListenerArray::RemoveComponent(IComponentEventListener *component)
{
    int componentType = component->GetType();
    bool (std::bitset<128ul>::*volatile testType)(size_t) const = &std::bitset<128ul>::test;
    if (!(m_unk_20.*testType)(componentType)) {
        return;
    }

    int count = m_unk_30;
    for (int index = 0; index < count; ++index) {
        if (pad_0[index] == component) {
            --count;
            m_unk_30 = count;
            pad_0[index] = pad_0[count];
            m_unk_20.set(component->GetType(), false);
            return;
        }
    }
}
