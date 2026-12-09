#ifndef TYPES_QUERYPTRARRAY_H
#define TYPES_QUERYPTRARRAY_H
#include <string.h>
#include "vidOCCLUSION_QUERY.h"

// d3dDRIVER's list of occlusion queries (+0xef0): slot 67 (007c7e50) creates a
// d3dOCCLUSION_QUERY and inserts it through 007c8080 (array in eax), slot 68 (007c7ee0)
// removes and deletes one. Same shape as IntArray; fields after count unknown.
struct QueryPtrArray {
    vidOCCLUSION_QUERY **data;                  // +0x00
    int count;                                  // +0x04
    void RemoveAt(int i)
    {
        memmove(&data[i], &data[i + 1], (count - i - 1) * sizeof(data[0]));
        count--;
    }
};

#endif
