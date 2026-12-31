// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/RandomGroup.h"
#include "functions.h"

namespace vox {

RandomGroup::~RandomGroup()
{
    int count = static_cast<int>(m_unk_24.size());
    for (int i = 0; i < count; ++i) {
        RandomGroupElement *element = m_unk_24[i];
        if (element) {
            VoxFree(element);
        }
    }
    for (std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator it = m_unk_30.begin();
         it != m_unk_30.end(); ++it) {
        RandomGroupElement *element = *it;
        if (element) {
            VoxFree(element);
        }
    }
    m_unk_30.clear();
}

}
