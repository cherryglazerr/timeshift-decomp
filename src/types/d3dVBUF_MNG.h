// d3dVBUF_MNG (RTTI .?AVd3dVBUF_MNG@@), vtable 00dba944, base vidVBUF_MNG. Created by gen\gen.py
// (gen9); hand-written since batch15 (slot signatures, pools), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members unknown.
#ifndef TYPES_D3DVBUF_MNG_H
#define TYPES_D3DVBUF_MNG_H
#include "vidVBUF_MNG.h"
#include "StreamBuffer.h"

struct d3dVBUF_MNG : vidVBUF_MNG {
    virtual ~d3dVBUF_MNG();                      // slot 0: 007c2ac0 (deleting)
    virtual void vf01();                         // slot 1: 007c2d70
    virtual void vf02();                         // slot 2: 007c2f60
    virtual void vf03(int type, StreamBuffer *buf, int offset, int size, const void *data);   // slot 3: 007c2fd0
    virtual void vf04();                         // slot 4: 007c3180
    virtual int vf05(int type, int size, const void *data, int a3);   // slot 5: 007c30c0
    virtual void vf06();                         // slot 6: 007c31f0
    virtual bool vf07(int a0);                   // slot 7: 007c3230
    virtual bool vf08(int a0, int a1);           // slot 8: 007c3240
    virtual void vf09(int a0, int a1, int a2, int a3, int a4); // slot 9: 007c3250
    virtual void vf10();                         // slot 10: 007c2c10
    virtual void vf11();                         // slot 11: 007c2c40
    virtual void vf12(int a0);                   // slot 12: 007c2c80
    virtual void vf13();                         // slot 13: 007c2ca0
    virtual void vf18();                         // slot 18: 00687370
    virtual void vf19();                         // slot 19: 00687376
    int unk_04[3];                               // +0x04 unknown
    StreamBuffer *pools[4];                      // +0x10 (by buffer type; type 2 uses pool 1)
};

#endif
