#pragma once
// The templates of heapsort.h, for the original files that have their own copy.
// After heapsort.h of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/core/heapsort.h"

namespace glitch { namespace core {

// Sinks an element into the heap; the array begins at 1
template<typename M0> void heapsink(M0 *array, int element, int max)
{
    while ((element << 1) < max) { // there is a left child
        int j = element << 1;

        if (j + 1 < max && array[j] < array[j + 1])
            j = j + 1; // take the right child

        if (array[element] < array[j]) {
            M0 t = array[j];
            array[j] = array[element];
            array[element] = t;
            element = j;
        } else {
            return;
        }
    }
}

template<typename M0> void heapsort(M0 *array, int size)
{
    M0 *virtualArray = array - 1; // so that the index of the first element is 1
    int virtualSize = size + 2;
    int i;

    for (i = (size - 1) / 2; i >= 0; --i)
        heapsink(virtualArray, i + 1, virtualSize - 1);

    for (i = size - 1; i >= 0; --i) {
        M0 t = array[0];
        array[0] = array[i];
        array[i] = t;
        heapsink(virtualArray, 1, i + 1);
    }
}

} }
