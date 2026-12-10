#ifndef TYPES_SAVELINK_H
#define TYPES_SAVELINK_H

// What SaveObj +0x20 / +0x2c point to: a float at +0x04 (sent quantised by SaveObj::Save
// 0098a9d0). Placeholder name.
struct SaveLink {
    int unk_00;                                 // +0x00 unknown
    float unk_04;                               // +0x04
};

#endif
