#ifndef TYPES_COPYBASE_H
#define TYPES_COPYBASE_H

struct CopyBase {
    int unk_00[16];
    void Assign(const CopyBase &o);             // 00491720 (this in eax, o in ecx)
};

#endif
