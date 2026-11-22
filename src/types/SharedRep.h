#ifndef TYPES_SHAREDREP_H
#define TYPES_SHAREDREP_H

// Reference-counted shared block (count first).
struct SharedRep {
    int refs;                                   // +0x00
};

#endif
