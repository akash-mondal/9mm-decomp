// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/CAnimationBlock.h"
#include "glitch/collada/CAnimationBlockSearchCompare.h"
#include "glitch/collada/COnDemandReader.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/SAnimationBlockSearchKey.h"
#include "glitch/collada/SAnimationSegment.h"
#include "glitch/collada/SCollada.h"
#include "glitch/IDevice.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include <algorithm>

namespace glitch { namespace res {

template<typename T0> inline onDemandPointer<T0> onDemand<T0>::get(onDemandReader &reader)
{
    onDemandPointer<T0> data(this);
    if (!m_unk_C) {
        m_unk_C = reinterpret_cast<T0 *>(new char[m_unk_8 & ~3]);
        reader.read(m_unk_8, m_unk_4, m_unk_C);
    }
    return data;
}

}}

namespace glitch { namespace collada {

CAnimationStreamingManager *CAnimationStreamingManager::Instance[2];

namespace {

// The arrays of the outputs are stored as distances from the word that holds them.

struct SOutput {
    int m_count;
    int m_values;
};

struct SOutputTable {
    int m_count;
    SOutput m_outputs[1];
};

inline SOutputTable *getOutputs(const res::onDemand<SAnimationData> &data)
{
    return reinterpret_cast<SOutputTable *>(data.m_unk_C);
}

inline void resolveOutputs(const res::onDemand<SAnimationData> &data)
{
    const int count = getOutputs(data)->m_count;
    for (int i = 0; i < count; ++i) {
        int &values = getOutputs(data)->m_outputs[i].m_values;
        values += reinterpret_cast<int>(&values);
    }
}

inline const char *getFileName(const CColladaDatabase &database)
{
    return database.m_resFile ? database.m_resFile->m_unk_C.c_str() : 0;
}

}

res::onDemandPointer<SAnimationData> SAnimationSegment::getData(res::onDemandReader &reader)
{
    if (m_unk_8.m_unk_0 == 0) {
        res::onDemandPointer<SAnimationData> data = m_unk_8.get(reader);
        resolveOutputs(*data.m_unk_0);
        return data;
    }

    if (m_unk_8.m_unk_0 == 1) {
        res::onDemandPointer<SAnimationData> data(&m_unk_8);
        if (m_unk_8.m_unk_4 == 0 && m_unk_8.m_unk_8 == 0) {
            resolveOutputs(*data.m_unk_0);
            m_unk_8.m_unk_8 = 1;
        }
        return data;
    }

    return res::onDemandPointer<SAnimationData>(&m_unk_8);
}

inline CAnimationBlock *CAnimationBlock::getBlock(const SAnimationBlockSearchKey &key)
{
    const bool wanted = key.m_colladaDatabase.m_resFile != 0;
    const bool loaded = m_colladaDatabase.m_resFile != 0;
    if (wanted != loaded || key.m_animationClip != m_animationClip)
        return 0;

    const int time = key.m_unk_C;
    CAnimationBlock *block = this;
    do {
        const SAnimationSegment *segment = block->m_animationSegment;
        if (time < segment->m_unk_0)
            block = block->m_unk_1C;
        else if (time > segment->m_unk_4)
            block = block->m_unk_18;
        else
            return block;
    } while (block && block != this);
    return 0;
}

void CAnimationStreamingManager::getAnimationBlock(SAnimationBlockSearchKey &key, boost::intrusive_ptr<CAnimationBlock> &block)
{
    CAnimationBlock *found = 0;
    CAnimationBlock *start = block.get();
    if (start) {
        const bool a = key.m_colladaDatabase.m_resFile != 0;
        const bool b = start->m_colladaDatabase.m_resFile != 0;
        if (a == b && key.m_animationClip == start->m_animationClip) {
            const int t = key.m_unk_C;
            CAnimationBlock *node = start;
            do {
                SAnimationSegment *s = node->m_animationSegment;
                if (t < s->m_unk_0) {
                    node = node->m_unk_1C;
                } else if (t > s->m_unk_4) {
                    node = node->m_unk_18;
                } else {
                    found = node;
                    break;
                }
            } while (node && node != start);
        }
    }
    if (found) {
        block = found;
        return;
    }
    found = getAnimationBlock(key);
    if (!found)
        return;
    block = found;
}

void CAnimationBlock::prepareNextBlock()
{
    int time;
    if (m_animationClip && m_animationClip->m_unk_8 <= m_animationSegment->m_unk_4) {
        time = m_animationClip->m_unk_4;
        if (m_animationSegment->m_unk_0 <= time) {
            m_unk_18 = this;
            return;
        }
    } else {
        time = m_animationSegment->m_unk_4 + 1;
    }

    SAnimationBlockSearchKey key(m_colladaDatabase, m_animationClip, time);
    m_unk_18 = CAnimationStreamingManager::Instance[0]->getAnimationBlock(key);
    m_unk_18->m_unk_1C = this;
}

CAnimationBlock *CAnimationStreamingManager::getAnimationBlock(SAnimationBlockSearchKey &key)
{
    if (key.m_colladaDatabase.getCollada()->m_animations.m_count == 0)
        return 0;

    std::vector<CAnimationBlock *, core::SAllocator<CAnimationBlock *> >::iterator it = std::lower_bound(m_unk_0.begin(), m_unk_0.end(), key, CAnimationBlockSearch());
    if (m_unk_0.end() != it) {
        CAnimationBlock *block = *it;
        const bool wanted = key.m_colladaDatabase.m_resFile != 0;
        const bool loaded = block->m_colladaDatabase.m_resFile != 0;
        if (wanted == loaded && key.m_animationClip == block->m_animationClip) {
            if (block->m_animationSegment->m_unk_0 <= key.m_unk_C && key.m_unk_C <= block->m_animationSegment->m_unk_4)
                return block;
            if (key.m_animationClip && (key.m_unk_C < read_again(key.m_animationClip->m_unk_4) || key.m_unk_C > key.m_animationClip->m_unk_8))
                return block;
        }
    }
    return new CAnimationBlock(key.m_colladaDatabase, key.m_animationClip, key.m_unk_C);
}


CAnimationBlock::CAnimationBlock(const CColladaDatabase &database, const SAnimationClip *clip, int time)
    : m_unk_0(0), m_colladaDatabase(database), m_animationClip(clip), m_unk_18(0), m_unk_1C(0)
{
    m_animationSegment = database.getAnimationSegment(time);

    const SCollada *collada = database.getCollada();
    io::IReadFile *file = 0;
    if (collada->m_sourceName)
        file = CResFileManager::Inst->m_device->m_fileSystem->createAndOpenFile(collada->m_sourceName->c_str());

    COnDemandReader reader(file);
    m_unk_14 = m_animationSegment->getData(reader);
    if (file)
        file->drop();

    CAnimationStreamingManager::Instance[0]->registerAnimationBlock(this);
    if (!m_animationClip)
        m_animationClip = &database.getCollada()->m_animationRange;
}

void CAnimationStreamingManager::registerAnimationBlock(CAnimationBlock *block)
{
    m_unk_0.insert(std::lower_bound(m_unk_0.begin(), m_unk_0.end(), block, CAnimationBlockSearchCompare()), block);
    block->grab();
    if (block->m_animationSegment->m_unk_8.m_unk_0 == 1)
        cache(block);
}

void CAnimationStreamingManager::cache(CAnimationBlock *block)
{
    SAnimationSegment *segment = block->m_animationSegment;
    if (m_unk_18 <= 0)
        return;

    checkMemoryUsage();
    const int size = segment->m_unk_8.m_unk_8;
    m_unk_1C += size;
    checkMemoryUsage();
    res::onDemandPointer<SAnimationData> data(&segment->m_unk_8);
    const char *name = getFileName(block->m_colladaDatabase);
    m_unk_C.push_back(SegmentCacheEntry(size, data, name));
}

void CAnimationStreamingManager::checkMemoryUsage()
{
    std::vector<SegmentCacheEntry, core::SAllocator<SegmentCacheEntry> >::iterator it = m_unk_C.begin();
    while (m_unk_18 < m_unk_1C && m_unk_C.end() != it) {
        if (it->m_unk_4.m_unk_0->m_unk_0 == 1) {
            m_unk_1C -= it->m_unk_0;
            it = m_unk_C.erase(it);
        } else {
            ++it;
        }
    }
    if (m_unk_18 < m_unk_1C)
        os::Printer::log("AnimationStreamingManager : Memory usage exceed maximum cache size", ELOGL_2);
}

void CAnimationStreamingManager::release(CColladaDatabase *database)
{
    std::vector<SegmentCacheEntry, core::SAllocator<SegmentCacheEntry> >::iterator it = m_unk_C.begin();
    std::vector<SegmentCacheEntry, core::SAllocator<SegmentCacheEntry> >::iterator end = m_unk_C.end();
    while (end != it) {
        if (it->m_unk_8 == getFileName(*database)) {
            m_unk_1C -= it->m_unk_0;
            it = m_unk_C.erase(it);
            end = m_unk_C.end();
        } else {
            it++;
        }
    }
}


void intrusive_ptr_release(CAnimationBlock *block)
{
    block->drop();
}

void CAnimationStreamingManager::unregisterAnimationBlock(CAnimationBlock *block)
{
    m_unk_0.erase(std::lower_bound(m_unk_0.begin(), m_unk_0.end(), block, CAnimationBlockSearchCompare()));
    block->drop();
}

void CAnimationBlock::drop()
{
    --m_unk_0;
    if (m_unk_0 != 1)
        return;

    if (!m_unk_1C || m_unk_1C->m_unk_0 == 1)
        free();
    else if (m_unk_18 && m_unk_18->m_unk_0 == 1)
        m_unk_18->free();
}

void CAnimationBlock::free()
{
    CAnimationStreamingManager::Instance[0]->unregisterAnimationBlock(this);
    delete this;
}

CAnimationBlock::~CAnimationBlock()
{
    if (m_unk_18 && m_unk_18 != this) {
        m_unk_18->m_unk_1C = 0;
        if (m_unk_18->m_unk_0 == 1)
            m_unk_18->free();
    }
    if (m_unk_1C && m_unk_1C != this)
        m_unk_1C->m_unk_18 = 0;
}

CAnimationStreamingManager::CAnimationStreamingManager()
    : m_unk_18(0), m_unk_1C(0)
{
    Instance[0] = this;
}

int COnDemandReader::read(int size, int offset, void *target, void (*)(int, int, void *, void *), void *)
{
    m_unk_4->seek(offset);
    return m_unk_4->read(target, size);
}

int COnDemandReader::read(int size, int offset, void *target)
{
    m_unk_4->seek(offset);
    return m_unk_4->read(target, size);
}

}}

glitch::collada::CAnimationStreamingManager::~CAnimationStreamingManager()
{
}
