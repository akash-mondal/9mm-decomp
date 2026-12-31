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
    int widthSize = (width % 16 > 0 ? width / 16 + 1 : width / 16) * 16;
    if (widthSize < 16)
        widthSize = 16;
    width = widthSize;
    int heightSize = (height % 16 > 0 ? height / 16 + 1 : height / 16) * 16;
    if (heightSize < 16)
        heightSize = 16;
    height = heightSize;
}

const texture_cache::region *texture_cache::find_used_region(int width, int height)
{
    int cells_w = width / kCellSize;
    int cells_h = height / kCellSize;

    region *best = NULL;
    key best_key;
    typedef hash<key, region *, fixed_size_hash<key> > UsedHash;
    for (UsedHash::iterator it = m_unk_30.begin(); it != m_unk_30.end(); ++it) {
        region *candidate = it->second;
        if (cells_w > candidate->m_unk_8 || cells_h > candidate->m_unk_C)
            continue;
        unsigned long long cand_clock = *reinterpret_cast<const unsigned long long *>(&candidate->m_unk_0);
        if (best && *reinterpret_cast<const unsigned long long *>(&best->m_unk_0) <= cand_clock)
            continue;
        best = candidate;
        best_key = it->first;
    }

    if (!best)
        return NULL;

    m_unk_30.erase(best_key);
    if (cells_w < best->m_unk_8 || cells_h < best->m_unk_C) {
        subdivide_region(best, cells_w, cells_h);
    }
    *reinterpret_cast<unsigned long long *>(&m_unk_8) = *reinterpret_cast<const unsigned long long *>(&m_unk_0);
    return best;
}

} // namespace gameswf
