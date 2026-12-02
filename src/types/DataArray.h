#ifndef TYPES_DATAARRAY_H
#define TYPES_DATAARRAY_H
#include "DataValue.h"

// Counted array of DataValue (DataList +0x04). Placeholder name.
struct DataArray {
    DataValue *items;                           // +0x00
    int count;                                  // +0x04
};

#endif
