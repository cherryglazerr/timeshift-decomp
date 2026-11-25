#ifndef TYPES_GUID_H
#define TYPES_GUID_H

// guiddef.h GUID (16 bytes).
struct GUID {
    unsigned long Data1;                        // +0x00
    unsigned short Data2;                       // +0x04
    unsigned short Data3;                       // +0x06
    unsigned char Data4[8];                     // +0x08
};

#endif
