#ifndef TYPES_K_H
#define TYPES_K_H

// 004a3750
struct K {
    int unk_00;
    char flag;                                  // +0x04
    int *p;                                     // +0x08
    int a;                                      // +0x0c
    int b;                                      // +0x10
    bool IsEmpty() const;
    int GetB();
};

#endif
