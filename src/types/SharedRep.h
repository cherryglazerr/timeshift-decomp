#ifndef TYPES_SHAREDREP_H
#define TYPES_SHAREDREP_H

// Reference-counted shared block (count first). For strings (probably the game's
// dsTSTRING<char>, RTTI) the characters follow at +0x0c (txmTEXTURE constructor 007630e0).
struct SharedRep {
    int refs;                                   // +0x00
    int length;                                 // +0x04
    int capacity;                               // +0x08
    char text[1];                               // +0x0c
};

#endif
