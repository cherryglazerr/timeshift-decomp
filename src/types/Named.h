#ifndef TYPES_NAMED_H
#define TYPES_NAMED_H

// Something with a name at +0xc (0058a930).
struct Named {
    int unk_00[3];
    char name[1];                               // +0x0c
};

#endif
