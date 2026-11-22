#ifndef TYPES_RESOWNER_H
#define TYPES_RESOWNER_H
#include "ResList.h"


// Common part of three classes whose shutdown methods are byte-identical
// (004a4650, 004aa170, 004c1530).
struct ResOwner {
    int unk_00[131];
    ResList list;                               // +0x20c
    int res;                                    // +0x230
    void ReleaseResources()
    {
        ReleaseResource(res);
        list.Clear();
    }
    static void __stdcall ReleaseResource(int h);   // 006ada00
};

#endif
