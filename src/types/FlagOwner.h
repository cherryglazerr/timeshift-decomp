#ifndef TYPES_FLAGOWNER_H
#define TYPES_FLAGOWNER_H
#include "FlagObj.h"


struct FlagOwner {
    int unk_00[74];
    FlagObj *obj;                               // +0x128
    void ClearFlag2();
    void SetFlag2();
};

#endif
