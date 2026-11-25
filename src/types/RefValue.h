#ifndef TYPES_REFVALUE_H
#define TYPES_REFVALUE_H
#include "RefObj.h"

// A script value of type "object" (sslDATA_TYPE_REFOBJ slots 2-4 work on it).
struct RefValue {
    int unk_00;
    RefObj *ref;                                // +0x04
};

#endif
