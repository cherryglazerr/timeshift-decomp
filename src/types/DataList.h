#ifndef TYPES_DATALIST_H
#define TYPES_DATALIST_H
#include "DataArray.h"

// The data of a list value (Gen_00d1fd0c::vf01 compares two). Placeholder name.
struct DataList {
    int unk_00;                                 // +0x00 unknown
    DataArray elems;                            // +0x04
};

#endif
