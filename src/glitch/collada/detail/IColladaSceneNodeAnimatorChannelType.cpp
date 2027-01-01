#include "std.h"
#include "fwd.h"
#include "glitch/collada/detail/IColladaSceneNodeAnimatorChannelType.h"
#include "glitch/ps/PSHalf.h"

namespace glitch { namespace collada { namespace detail {

enum { CHANNEL_TYPE_COUNT = 92 };

typedef std::bitset<CHANNEL_TYPE_COUNT> ChannelTypeSet;

// every pair of a group goes together
#define SET_COMPATIBLE_2(a, b) table[a][b] = true; table[b][a] = true;
#define SET_COMPATIBLE_3(a, b, c) SET_COMPATIBLE_2(a, b) SET_COMPATIBLE_2(a, c) SET_COMPATIBLE_2(b, c)
#define SET_COMPATIBLE_4(a, b, c, d) SET_COMPATIBLE_3(a, b, c) SET_COMPATIBLE_2(d, a) SET_COMPATIBLE_2(d, b) SET_COMPATIBLE_2(d, c)
#define SET_COMPATIBLE_5(a, b, c, d, e) SET_COMPATIBLE_4(a, b, c, d) SET_COMPATIBLE_4(e, b, c, d) SET_COMPATIBLE_2(e, a)

// which channel types may be blended with each other: for every type the set of the types it goes with
ChannelTypeSet *constructCompatibilityTable()
{
    static ChannelTypeSet table[CHANNEL_TYPE_COUNT];

    for (unsigned int i = 0; i != CHANNEL_TYPE_COUNT; ++i) {
        for (unsigned int j = 0; j != CHANNEL_TYPE_COUNT; ++j)
            table[i][j] = 0;
        table[i][i] = 1;
    }

    SET_COMPATIBLE_5(87, 88, 89, 90, 91)
    SET_COMPATIBLE_5(81, 82, 83, 84, 85)
    SET_COMPATIBLE_5(21, 22, 23, 24, 25)
    SET_COMPATIBLE_5(76, 77, 78, 79, 80)
    SET_COMPATIBLE_5(71, 72, 73, 74, 75)
    SET_COMPATIBLE_4(10, 11, 12, 13)
    SET_COMPATIBLE_4(1, 2, 3, 4)
    SET_COMPATIBLE_5(5, 6, 7, 8, 9)
    return table;
}

std::bitset<92> *IColladaSceneNodeAnimatorChannelType::CompatibilityTable = constructCompatibilityTable();

}}}
