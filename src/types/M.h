#ifndef TYPES_M_H
#define TYPES_M_H

// 004b0470: a count followed by count 8-byte items.
struct M {
    int n;
    char data[1];                               // +0x04
    M *Copy(const M *o);
};

#endif
