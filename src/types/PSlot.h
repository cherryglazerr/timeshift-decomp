#ifndef TYPES_PSLOT_H
#define TYPES_PSLOT_H

// One {0, -1} pair of ResHolder (was P; 00984f40, 009730f0, 00985310...). Meaning unknown.
struct PSlot {
    int unk_00;                                 // +0x00 (cleared on release)
    int unk_04;                                 // +0x04 (set to -1 on release)
    PSlot() : unk_00(0), unk_04(-1) {}          // ResHolder's constructor 00984a30 builds 17 of them
    void Reset()
    {
        unk_00 = 0;
        unk_04 = -1;
    }
    void Set(int a, int b)                      // 00985a50 (source object, byte offset)
    {
        unk_00 = a;
        unk_04 = b;
    }
};

#endif
