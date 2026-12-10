// Placeholder (batch16, by hand in the generator's naming) for the class whose vtable is at
// 00d9bcb8 (no RTTI locator, one slot: the scalar deleting destructor 00571840, which inlines the
// empty destructor). The destructor itself is emitted out of line at 00571860 (7 bytes, no
// caller: kept by /OPT:NOREF). Listed in data/genclasses.csv.
#ifndef TYPES_GEN_00D9BCB8_H
#define TYPES_GEN_00D9BCB8_H
#include "../Vec3.h"

struct Gen_00d9bcb8 {
    Gen_00d9bcb8();                          // 00571790 (LTCG: this in eax; only caller 00522ca0)
    virtual ~Gen_00d9bcb8();                 // 00571860; slot 0: 00571840 (scalar deleting destructor)
    int unk_04;                              // +0x04
    Vec3 unk_08;                             // +0x08
    int unk_14;                              // +0x14 unknown
    int unk_18[4];                           // +0x18 (zeroed together with unk_30)
    int unk_28;                              // +0x28 unknown
    int unk_2c;                              // +0x2c
    int unk_30[4];                           // +0x30
    int unk_40;                              // +0x40
    int unk_44[148];                         // +0x44 unknown
    Vec3 unk_294;                            // +0x294 (1, 0, 0)
    int unk_2a0;                             // +0x2a0 unknown
    int unk_2a4;                             // +0x2a4
    Vec3 unk_2a8;                            // +0x2a8 (g_baseDir)
    int unk_2b4;                             // +0x2b4
    int unk_2b8;                             // +0x2b8
    int unk_2bc;                             // +0x2bc
    int unk_2c0;                             // +0x2c0
    int unk_2c4;                             // +0x2c4
    int unk_2c8;                             // +0x2c8
};

#endif
