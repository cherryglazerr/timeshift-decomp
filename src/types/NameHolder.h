#ifndef TYPES_NAMEHOLDER_H
#define TYPES_NAMEHOLDER_H
#include "SharedRef.h"


// 006c69b0
struct NameHolder {
    int unk_00[36];
    SharedRef name;                             // +0x90
    void SetName(const SharedRef &n);
};

#endif
