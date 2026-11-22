#ifndef TYPES_LISTVIEW_H
#define TYPES_LISTVIEW_H
#include "WinTypes.h"


// 00754420 (param in eax, this in edx)
struct ListView {
    int unk_00[3];
    HWND hwnd;                                  // +0x0c
    int FindByParam(long param) const;
};

#endif
