#ifndef TYPES_NAMEDRES_H
#define TYPES_NAMEDRES_H

// Something with a texture name at +0x0c, reached from Gen_00daa210's description (00670700).
// Placeholder name; the name's length is a guess.
struct NamedRes {
    int unk_00[3];                              // +0x00 unknown
    char name[64];                              // +0x0c
};

#endif
