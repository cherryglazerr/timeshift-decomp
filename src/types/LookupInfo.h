#ifndef TYPES_LOOKUPINFO_H
#define TYPES_LOOKUPINFO_H

struct LookupInfo {
    char name[64];                              // +0x00 (compared by LookupTable::FindIndex; the
                                                // length is a guess, at most 0x54)
    int unk_40[5];                              // +0x40 unknown
    float length;                               // +0x54
    int unk_58[10];
    int state;                                  // +0x80
    float Evaluate(float t);                    // 00951260 (placeholder name)
};

#endif
