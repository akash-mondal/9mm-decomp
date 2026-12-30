#include "vox/NativePlaylist.h"
#include "vox/PlaylistElement.h"
#include "vox/SegmentGroup.h"

namespace vox {

PlaylistElement *NativePlaylist::GetPlaylistElement()
{
    int groupCount = static_cast<int>(m_unk_24.size());
    if (m_unk_14 == 0) {
        return NULL;
    }

    int elementIndex = -1;
    int tried = 0;

    if (m_unk_4 == 0) {
        elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
        if (elementIndex == -1) {
            m_unk_18 = m_unk_C;
            ++m_unk_C;
            if (m_unk_C >= static_cast<int>(m_unk_24.size())) {
                m_unk_C = 0;
                m_unk_20 = m_unk_14;
                --m_unk_14;
                for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
                    m_unk_24[i]->Reset(1);
                }
            }
            if (m_unk_14 == 0) {
                return NULL;
            }
            elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
        }
    } else {
        while (elementIndex == -1) {
            if (tried >= groupCount) {
                return NULL;
            }
            elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
            ++tried;
            if (elementIndex == -1 && tried == groupCount) {
                m_unk_20 = m_unk_14;
                --m_unk_14;
                for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
                    m_unk_24[i]->Reset(1);
                }
                m_unk_18 = m_unk_C;
                m_unk_C = 0;
                if (m_unk_14 != 0) {
                    elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
                }
            }
            m_unk_18 = m_unk_C;
            if (m_unk_C + 1 < groupCount) {
                m_unk_C = m_unk_C + 1;
            } else {
                m_unk_C = 0;
            }
        }
    }

    if (elementIndex <= -1) {
        return NULL;
    }

    m_unk_1C = m_unk_10;
    m_unk_10 = elementIndex;
    return m_unk_30[elementIndex];
}

}
