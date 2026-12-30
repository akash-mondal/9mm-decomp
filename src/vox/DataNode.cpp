#include "vox/DataNode.h"
#include "functions.h"
#include "globals.h"

void vox::DataNode::DropNodes()
{
    if (reinterpret_cast<vox::DataNode *>(m_unk_8)) {
        reinterpret_cast<vox::DataNode *>(m_unk_8)->DropNodes();
        if (m_unk_8) {
            VoxFree(m_unk_8);
        }
    }
}
