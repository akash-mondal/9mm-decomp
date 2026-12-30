#include "game/CCollisionZone.h"

struct IteratorCategory {
    unsigned char value;
};

extern "C" std::vector<CCollisionComponent*>::iterator fn_00444e24(
    std::vector<CCollisionComponent*>::iterator, std::vector<CCollisionComponent*>::iterator,
    CCollisionComponent **, IteratorCategory);
extern "C" void fn_0044448e(std::vector<CCollisionComponent*> *, std::vector<CCollisionComponent*>::iterator);

void CCollisionZone::RemoveCollisionObject(CCollisionComponent *component)
{
    IteratorCategory category = {0};
    std::vector<CCollisionComponent*>::iterator it =
        fn_00444e24(m_unk_0.begin(), m_unk_0.end(), &component, category);
    fn_0044448e(&m_unk_0, it);
}
