#ifndef TYPES_J_H
#define TYPES_J_H

// 00486790 (and the 004a3750 variants in src/try5.cpp).
struct J {
    int unk_00;
    char flag;                                  // +0x04
    int *p;                                     // +0x08
    int a;                                      // +0x0c
    int b;                                      // +0x10
    bool IsEmpty() const;
    bool HasValue() const;
    int GetA1();
    int GetA2();
    int GetA3();
    int GetA4();
    int GetA5();
    int GetA6();
    int GetB1();
    int GetB2();
};

#endif
