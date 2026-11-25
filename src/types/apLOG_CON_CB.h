#ifndef TYPES_APLOG_CON_CB_H
#define TYPES_APLOG_CON_CB_H
#include "con_CONSOLE_CALLBACK.h"
#include "OwnedBuffer.h"

// apLOG_CON_CB (RTTI, base con::CONSOLE_CALLBACK), vtable 00dbc5c0. Overrides slots 0, 1,
// 2 and 5; slot 5 answers the console command "Pick". Implicit destructor: the deleting
// destructor 007e6fa0 destroys buffer, then runs ~CONSOLE_CALLBACK, and stores no
// apLOG_CON_CB vtable (a user-written destructor body would).
class apLOG_CON_CB : public con::CONSOLE_CALLBACK {
public:
    virtual void vf01();                        // 007e7120
    virtual void vf02();                        // 007e7180
    virtual int vf05(int a, int b, int c, int d);   // 007e71b0

    int unk_08;                                 // +0x08
    OwnedBuffer buffer;                         // +0x0c
    int unk_10[2];
    int unk_18;                                 // +0x18
};

#endif
