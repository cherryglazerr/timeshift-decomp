#ifndef TYPES_NAMEDREC68_H
#define TYPES_NAMEDREC68_H
#include <string.h>

// A 68-byte entry of NamedRec68Array, sorted by the name at its start (00951140).
// Placeholder name; the name's length is unknown.
struct NamedRec68 {
    char name[4];                               // +0x00 (zero-terminated, longer in the game)
    int unk_04[16];                             // +0x04 unknown
};

// Order of NamedRec68 by name (passed by value, an empty object, to NamedRec68Array::Find).
// Placeholder name.
struct NamedRec68Compare {
    int operator()(const NamedRec68 &a, const char *b) const { return strcmp(a.name, b); }
};

// A sorted array of NamedRec68 (Find 00951140). Placeholder name.
struct NamedRec68Array {
    NamedRec68 *data;                           // +0x00
    int count;                                  // +0x04
    int Find(const char *name, NamedRec68Compare cmp);  // 00951140 (placeholder name)
};

#endif
