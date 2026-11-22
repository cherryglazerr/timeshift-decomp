#ifndef TYPES_LOOKUPTABLE_H
#define TYPES_LOOKUPTABLE_H
#include "LookupInfo.h"


struct LookupTable {
    LookupInfo *Find(int key);                  // 00951560
};

#endif
