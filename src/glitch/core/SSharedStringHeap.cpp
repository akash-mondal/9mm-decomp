// glitch/core/SSharedStringHeap.cpp
// All shared strings with the same text use one block of memory; a hash set finds it.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "glitch/ps/PSHalf.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/os/Printer.h"
#include <boost/unordered_set.hpp>
#include <algorithm>
#include <string.h>

namespace glitch {
int registerInitStep(void (*step)(bool));
}

namespace glitch { namespace core { namespace detail {

namespace {

class CSharedStringHeap {
public:
    struct SHash {
        std::size_t operator()(const SSharedStringHeapEntry &entry) const
        {
            std::size_t hash = 0;
            for (const char *c = entry.m_unk_0->getText(); *c; ++c)
                hash ^= *c + 0x9e3779b9 + (hash << 6) + (hash >> 2); // as boost::hash_combine
            return hash;
        }
    };
    struct SEqual {
        bool operator()(const SSharedStringHeapEntry &a, const SSharedStringHeapEntry &b) const
        {
            if (!a.m_unk_0->m_unk_4 || !b.m_unk_0->m_unk_4)
                return strcmp(a.m_unk_0->getText(), b.m_unk_0->getText()) == 0;
            return a.m_unk_0 == b.m_unk_0;
        }
    };
    typedef boost::unordered_set<SSharedStringHeapEntry, SHash, SEqual, SAllocator<SSharedStringHeapEntry> > Entries;

    ~CSharedStringHeap()
    {
        if (!m_entries.empty())
            os::Printer::log("Shared string objects not properly cleaned up", ELOGL_3);
    }

    static SSharedStringHeapEntry::SData EmptyString;
    Entries m_entries;
};

CSharedStringHeap *SharedStringHeap = 0;
SSharedStringHeapEntry::SData CSharedStringHeap::EmptyString(1);

void initSharedStringHeap(bool isStart)
{
    if (isStart) {
        SharedStringHeap = new CSharedStringHeap;
    } else {
        delete SharedStringHeap;
        SharedStringHeap = 0;
    }
}

}

SSharedStringHeapEntry::SData *SSharedStringHeapEntry::SData::get(const char *text, bool create)
{
    CSharedStringHeap::Entries &entries = SharedStringHeap->m_entries;
    if (!text)
        return 0;
    if (!*text)
        return &CSharedStringHeap::EmptyString;

    SData key(text);
    if (create) {
        const std::pair<CSharedStringHeap::Entries::iterator, bool> inserted = entries.insert(SSharedStringHeapEntry(&key));
        if (inserted.second)
            inserted.first->commit();
        return inserted.first->m_unk_0;
    }
    CSharedStringHeap::Entries::iterator found = entries.find(SSharedStringHeapEntry(&key));
    if (found == entries.end())
        return 0;
    return found->m_unk_0;
}

void SSharedStringHeapEntry::commit() const
{
    const char *text = m_unk_0->m_externalText;
    SData *data = reinterpret_cast<SData *>(new char[std::max<std::size_t>(sizeof(SData), strlen(text) + 5)]);
    m_unk_0 = data;
    if (data) {
        data->m_unk_0 = 0;
        strcpy(reinterpret_cast<char *>(&data->m_unk_4), text);
    }
}

void SSharedStringHeapEntry::SData::release(SData *data)
{
    CSharedStringHeap::Entries &entries = SharedStringHeap->m_entries;
    entries.erase(SSharedStringHeapEntry(data));
    delete[] reinterpret_cast<char *>(data);
}

bool registerSharedStringHeapInit()
{
    static bool isRegistered = false;
    if (!isRegistered) {
        registerInitStep(initSharedStringHeap);
        isRegistered = true;
    }
    return false;
}

namespace {
int initSharedStringHeapDummy = registerSharedStringHeapInit();
}

}}}

