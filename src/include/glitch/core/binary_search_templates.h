#pragma once
// The template of heapsort.h, for the original files that have their own copy.
#include "glitch/core/heapsort.h"
#include <algorithm>

namespace glitch { namespace core {

template<typename M0, typename M1> int binary_search(const std::vector<M0, M1> &array, const M0 &element)
{
    if (array.empty())
        return -1;

    typename std::vector<M0, M1>::const_iterator found = std::lower_bound(array.begin(), array.end(), element);
    if (found != array.end() && !(*found < element) && !(element < *found))
        return std::distance(array.begin(), found);
    return -1;
}

} }
