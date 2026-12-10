#ifndef TYPES_LOOKUPKEY_H
#define TYPES_LOOKUPKEY_H

// An entry key with a time and a weight, passed to Gen_0095e780::ApplyKey (00981c60, caller
// 0056bfb0). Placeholder name.
struct LookupKey {
    int key;                                    // +0x00
    float t;                                    // +0x04
    float w;                                    // +0x08
};

#endif
