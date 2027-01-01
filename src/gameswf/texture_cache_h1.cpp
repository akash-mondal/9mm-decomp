// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/texture_cache.h"
#include "functions.h"

namespace gameswf {

static const int kCellSize = 16;

static inline int round_up_to_cells(int size)
{
    int cells = size / kCellSize;
    if (size % kCellSize > 0)
        ++cells;
    int result = cells * kCellSize;
    return result >= kCellSize ? result : kCellSize;
}

void texture_cache::get_region_size_requirement(int &width, int &height)
{
    const int wq = width / 16;
    const int wr = width % 16;
    int widthSize = (wr > 0 ? wq + 1 : wq) * 16;
    if (widthSize < 16)
        widthSize = 16;
    width = widthSize;
    const int hq = height / 16;
    const int hr = height % 16;
    int heightSize = (hr > 0 ? hq + 1 : hq) * 16;
    if (heightSize < 16)
        heightSize = 16;
    height = heightSize;
}

static inline unsigned long long timestamp(const texture_cache::region *r)
{
    return *reinterpret_cast<const unsigned long long *>(&r->m_unk_0);
}

const texture_cache::region *texture_cache::find_used_region(int width, int height)
{
    int cells_w = width / kCellSize;
    int cells_h = height / kCellSize;

    region *best = NULL;
    key best_key;
    typedef hash<key, region *, fixed_size_hash<key> > UsedHash;
    for (UsedHash::const_iterator it = m_unk_30.begin(); it != m_unk_30.end(); ++it) {
        region *candidate = it->second;
        if (cells_w <= candidate->m_unk_8 && cells_h <= candidate->m_unk_C && (!best || timestamp(candidate) < timestamp(best))) {
            best_key = it->first;
            best = it->second;
        }
    }

    if (best) {
        m_unk_30.erase(best_key);
        if (cells_w < best->m_unk_8 || cells_h < best->m_unk_C) {
            subdivide_region(best, cells_w, cells_h);
        }
        *reinterpret_cast<unsigned long long *>(&m_unk_8) = *reinterpret_cast<const unsigned long long *>(&m_unk_0);
    }
    return best;
}

} // namespace gameswf
