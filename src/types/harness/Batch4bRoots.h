#ifndef TYPES_HARNESS_BATCH4BROOTS_H
#define TYPES_HARNESS_BATCH4BROOTS_H
#include "NamedTable.h"
#include "../BlockSet.h"


// LTCG harness root for src/ltcg/batch4b.cpp (not a game type).
struct Batch4bRoots {
    const char *mode;
    const char *key;
    NamedTable table;
    BlockSet set;
    void Go();
};

#endif
