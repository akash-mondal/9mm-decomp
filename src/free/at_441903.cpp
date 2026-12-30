#include "game/PriorityQSort.h"
#include "game/PriorityQHeap.h"
#include "functions.h"
#include "globals.h"

void __gl_pqSortDeletePriorityQ(PriorityQSort *priorityQSort)
{
    if (priorityQSort->m_priorityQHeap) {
        __gl_pqHeapDeletePriorityQ(priorityQSort->m_priorityQHeap);
    }
    if (reinterpret_cast<void *>(priorityQSort->m_unk_8)) {
        free(reinterpret_cast<void *>(priorityQSort->m_unk_8));
    }
    if (reinterpret_cast<void *>(priorityQSort->m_unk_4)) {
        free(reinterpret_cast<void *>(priorityQSort->m_unk_4));
    }
    free(priorityQSort);
}

void __gl_pqHeapDeletePriorityQ(PriorityQHeap *priorityQHeap)
{
    free(reinterpret_cast<void *>(priorityQHeap->m_unk_4));
    free(reinterpret_cast<void *>(priorityQHeap->m_unk_0));
    free(priorityQHeap);
}
