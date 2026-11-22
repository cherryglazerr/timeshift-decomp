#ifndef TYPES_BINDINGPAIR_H
#define TYPES_BINDINGPAIR_H

// One (key, button) pair of a BindingIter's list.
struct BindingPair {
    short key;                                  // +0x00
    unsigned char button;                       // +0x02
    unsigned char unk_03;
};

#endif
