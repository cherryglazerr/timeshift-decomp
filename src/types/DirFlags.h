#ifndef TYPES_DIRFLAGS_H
#define TYPES_DIRFLAGS_H

// DirHolder's flag word (+0x04). Clear in its own type gives one `and [m], ~mask`
// (DirHolder::SetDir 009a5750). Placeholder name.
struct DirFlags {
    unsigned int bits;
    bool IsBit13() const { return (bits >> 13) & 1; }
    void Clear(unsigned int mask) { bits &= ~mask; }
};

#endif
