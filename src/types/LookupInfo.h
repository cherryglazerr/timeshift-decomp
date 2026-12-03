#ifndef TYPES_LOOKUPINFO_H
#define TYPES_LOOKUPINFO_H

struct LookupInfo {
    int unk_00[21];
    float length;                               // +0x54
    int unk_58[10];
    int state;                                  // +0x80
    float Evaluate(float t);                    // 00951260 (placeholder name)
};

#endif
