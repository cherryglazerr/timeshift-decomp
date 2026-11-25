#ifndef TYPES_RESHOLDER_H
#define TYPES_RESHOLDER_H

struct ResHolder {
    int unk_00[41];
    void *handle;                               // +0xa4: heap block (freed with operator delete)
};

#endif
