#ifndef TYPES_VIDSHADER_KEYS_H
#define TYPES_VIDSHADER_KEYS_H

// Receives the 64-bit vertex keys a pass needs for a define mask (vidPASS slot 23).
// Name and layout unknown; only slot 1 is used.
class vidSHADER_KEYS {
public:
    virtual void vf00();
    virtual void Add(unsigned __int64 key);                                 // slot 1
};

#endif
