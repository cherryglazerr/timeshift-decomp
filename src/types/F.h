#ifndef TYPES_F_H
#define TYPES_F_H

// 004133b0
struct F {
    unsigned flags;
    void SetFlag(unsigned mask, int on);
};

#endif
