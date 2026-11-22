#ifndef TYPES_HARNESS_NAMEDTABLE_H
#define TYPES_HARNESS_NAMEDTABLE_H
#include "../NamedEntry.h"


// LTCG harness helper for src/ltcg/batch4b.cpp (not a game type).
struct NamedTable {
    NamedEntry *items[8];
    int count;
};

#endif
