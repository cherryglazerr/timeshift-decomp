#ifndef TYPES_DATAVALUE_H
#define TYPES_DATAVALUE_H
#include "gen/Gen_009937d0.h"

// A typed value (8 bytes): its type object (Gen_009937d0 family) and its data.
// Placeholder name.
struct DataValue {
    Gen_009937d0 *type;                         // +0x00
    void *data;                                 // +0x04 (a DataList for list types)
};

#endif
