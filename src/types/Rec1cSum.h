#ifndef TYPES_REC1CSUM_H
#define TYPES_REC1CSUM_H
#include "Rec1c.h"

// PLACEHOLDER: a Rec1c followed by two sums of the referenced stream's ushort fields and a count
// (Set 00973960 starts from one record, Add 009713c0 adds one).
struct Rec1cSum : Rec1c {
    int sum3c;                                  // +0x1c (vidSTREAM::unk_3c)
    int sum38;                                  // +0x20 (vidSTREAM::unk_38)
    int count;                                  // +0x24

    void Set(const Rec1c &r);                   // 00973960 (placeholder name)
    void Add(const Rec1c &r);                   // 009713c0 (placeholder name)
};

#endif
