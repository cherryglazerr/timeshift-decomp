#ifndef TYPES_TXMDESC_H
#define TYPES_TXMDESC_H

// Texture description filled by txmTEXTURE::vf20 and by 0099c890 (txmTEXTURE::vf09,
// 00764540). 48 bytes; unk_0c starts at 1, the rest at 0.
struct txmDESC {
    int unk_00;                                 // +0x00
    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08
    int unk_0c;                                 // +0x0c
    int unk_10;                                 // +0x10
    int unk_14;                                 // +0x14
    int unk_18;                                 // +0x18
    int unk_1c[5];                              // +0x1c

    txmDESC()
    {
        unk_00 = 0;
        unk_04 = 0;
        unk_08 = 0;
        unk_0c = 1;
        unk_10 = 0;
        unk_14 = 0;
        unk_18 = 0;
        unk_1c[0] = 0;
        unk_1c[1] = 0;
        unk_1c[2] = 0;
        unk_1c[3] = 0;
        unk_1c[4] = 0;
    }
};

#endif
