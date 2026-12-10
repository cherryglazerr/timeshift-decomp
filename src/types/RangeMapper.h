#ifndef TYPES_RANGEMAPPER_H
#define TYPES_RANGEMAPPER_H

// An object that maps a value from [unk_44, unk_48] onto [0, unk_54] (mode 0) or back down
// (other modes), or to 0 (mode 2), through MapRangeClamped (009513c0). Placeholder name.
struct RangeMapper {
    int unk_00[17];                             // +0x00 unknown
    float unk_44;                               // +0x44
    float unk_48;                               // +0x48
    int unk_4c[2];                              // +0x4c unknown
    float unk_54;                               // +0x54
    int unk_58[10];                             // +0x58 unknown
    int mode;                                   // +0x80
    float Map(float x);                         // 009513c0 (placeholder name)
};

#endif
