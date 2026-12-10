#ifndef TYPES_LOOKUPTABLE_H
#define TYPES_LOOKUPTABLE_H
#include "LookupInfo.h"
#include "LookupList.h"
#include "LookupSource.h"

struct Gen_0095e780;

struct LookupTable {
    int unk_00[33];                             // +0x00 unknown
    Gen_0095e780 *blender;                      // +0x84 (00981c60 calls its Blend 0095e670;
                                                // placeholder name)
    int unk_88[9];                              // +0x88 unknown
    LookupList *list;                           // +0xac
    LookupInfo *current;                        // +0xb0 (key -2)
    int unk_b4[71];                             // +0xb4 unknown
    LookupSource *source;                       // +0x1d0
    LookupInfo *Find(int key);                  // 00951560
    int FindIndex(const char *name);            // 009515c0 (placeholder name)
    int Count() const
    {
        int n = 0;
        if (list)
            n = list->count;
        else if (source)
            n = source->count;
        return n;
    }
};

#endif
