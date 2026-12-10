#ifndef TYPES_ITEMDOUBLEBUFFER_H
#define TYPES_ITEMDOUBLEBUFFER_H
#include "ApArray.h"
#include "ListItem.h"

// Orders two ListItems by the int at +0x1c of the objects their first fields point to (null
// pointers compare equal). qsort callback; placeholder name.
int __cdecl CompareListItems(const void *a, const void *b);    // 009b8080

// PLACEHOLDER: an unknown class (no vtable reference; caller 00946220) holding two arrays of
// ListItem (the same 0x1c-byte record and reset as the NodeList payload, module 009b8xxx).
// Flip (009b8500) swaps them, destroys the old contents and sorts the new front array.
struct ItemDoubleBuffer {
    ApArray<ListItem> front;                    // +0x00
    ApArray<ListItem> back;                     // +0x0c
    int unk_18;                                 // +0x18

    void Flip();                                // 009b8500 (placeholder name)
};

#endif
