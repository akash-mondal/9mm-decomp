#pragma once
// The original has its own copy per type of these: only declared, a call links to the original.
#include "std.h"
#include "fwd.h"

namespace glitch { namespace core {
template<typename M0> void heapsink(M0 *array, int element, int max);
template<typename M0> void heapsort(M0 *array, int size);
template<typename M0, typename M1> int binary_search(const std::vector<M0, M1> &array, const M0 &element); // -1 when missing; the array must be sorted
}}
