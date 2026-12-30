#include "Menus/IgmShopExtendedMagsMenu.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

namespace Menus {

void IgmShopExtendedMagsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *obj = m_unk_5C[i];
        int buttonId = obj->m_unk_8;
        if (obj->m_unk_C == 0 && static_cast<unsigned int>(buttonId - 0xaf) < 6)
        {
            glitch::core::recti &bounds = obj->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int curIdx = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (i == curIdx || i == curIdx - 1 || i == curIdx + 1)
            {
                FlashEventableObject *itemObj = m_unk_5C[i];
                if (itemObj->m_unk_4 != FlashEventableObject::E_STATE_8)
                    itemObj->SetState(FlashEventableObject::E_STATE_0);
            }
            else
            {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

}
