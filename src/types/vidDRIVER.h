// vidDRIVER (RTTI .?AVvidDRIVER@@), vtable 00db5a3c, no base classes. Created by gen\gen.py
// (gen9, gen13); hand-written since batch15 (slot signatures), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members: only the fields generated getters/setters use.
#ifndef TYPES_VIDDRIVER_H
#define TYPES_VIDDRIVER_H
#include "vidDRIVER_FLAGS.h"
#include "VtxEntry.h"

struct txmD3D_TEX;
struct StreamSource;
class vidOCCLUSION_QUERY;

struct vidDRIVER {
    virtual ~vidDRIVER();                        // slot 0: 0076f990 (deleting)
    virtual int vf01();                          // slot 1: 0076f5e0
    virtual void vf02();                         // slot 2: 0076f5f0
    virtual void vf03();                         // slot 3: 0076f600
    virtual int vf04();                          // slot 4: 0076f610
    virtual void vf05();                         // slot 5: 0076f620
    virtual void vf06();                         // slot 6: 0076fc70
    virtual void vf07();                         // slot 7: 0076fc90
    virtual int vf08(int index, int arg, __int64 flags);   // slot 8: 0076fcd0 (select an entry)
    virtual void vf09();                         // slot 9: 0076fdd0
    virtual void vf10();                         // slot 10: 0076ff00
    virtual void vf11();                         // slot 11: 0076ff50
    virtual void vf12(int a0, int a1);           // slot 12: 0076f630
    virtual int vf13();                          // slot 13: 0076f640
    virtual void vf14();                         // slot 14: 0076f650
    virtual void vf15();                         // slot 15: 00770130
    virtual void vf16();                         // slot 16: 00770160
    virtual void vf17();                         // slot 17: 007701a0
    virtual void vf18();                         // slot 18: 00770180
    virtual void vf19();                         // slot 19: 0076f660
    virtual void vf20();                         // slot 20: 0076f670
    virtual void vf21();                         // slot 21: 007701d0
    virtual void vf22();                         // slot 22: 00770210 (end a frame)
    virtual void vf23(int a0);                   // slot 23: 00770120
    virtual void vf24() = 0;                     // slot 24: pure
    virtual void vf25() = 0;                     // slot 25: pure
    virtual void vf26(int a0);                   // slot 26: 0076f680
    virtual void vf27(int a0, int a1);           // slot 27: 0076f690
    virtual void vf28(int a0, int a1);           // slot 28: 0076f6a0
    virtual void vf29(int a0);                   // slot 29: 0076f6b0
    virtual void vf30();                         // slot 30: 0076f6c0
    virtual void vf31();                         // slot 31: 0076f6d0
    virtual void vf32();                         // slot 32: 007702d0
    virtual void vf33();                         // slot 33: 007702e0
    virtual void vf34();                         // slot 34: 0076fff0
    virtual void vf35(int x, int y, int w, int h, float minZ, float maxZ) = 0;   // slot 35: pure (viewport)
    virtual void vf36() = 0;                     // slot 36: pure
    virtual int vf37(txmD3D_TEX *dst, txmD3D_TEX *src) = 0;   // slot 37: pure (d3dDRIVER: StretchRect)
    virtual void vf38() = 0;                     // slot 38: pure
    virtual int vf39(int a0, int a1);            // slot 39: 0076f6e0
    virtual void vf40(int a0, int a1, int a2);   // slot 40: 0076f6f0
    virtual void vf41();                         // slot 41: 0076f700
    virtual void vf42() = 0;                     // slot 42: pure
    virtual void vf43() = 0;                     // slot 43: pure
    virtual void vf44() = 0;                     // slot 44: pure
    virtual void vf45() = 0;                     // slot 45: pure
    virtual void vf46() = 0;                     // slot 46: pure
    virtual void vf47(int a) = 0;                // slot 47: pure
    virtual void vf48(int a, int b) = 0;         // slot 48: pure
    virtual void vf49() = 0;                     // slot 49: pure
    virtual void vf50();                         // slot 50: 0076f710
    virtual void vf51() = 0;                     // slot 51: pure
    virtual void vf52() = 0;                     // slot 52: pure
    virtual void vf53() = 0;                     // slot 53: pure
    virtual void vf54(int color, int alpha) = 0; // slot 54: pure (d3dDRIVER: colour write mask)
    virtual void vf55(float bias, float slope) = 0;   // slot 55: pure (d3dDRIVER: depth bias states)
    virtual void vf56(int wireframe) = 0;        // slot 56: pure (d3dDRIVER: fill mode)
    virtual void vf57() = 0;                     // slot 57: pure
    virtual void vf58() = 0;                     // slot 58: pure
    virtual void vf59() = 0;                     // slot 59: pure
    virtual void vf60() = 0;                     // slot 60: pure
    virtual void vf61(int write, int test, int func) = 0;   // slot 61: pure (d3dDRIVER: depth states)
    virtual void vf62(int stream, StreamSource *src) = 0;   // slot 62: pure (d3dDRIVER: SetStreamSource)
    virtual void vf63(int a0, int a1);           // slot 63: 0076f720
    virtual void vf64() = 0;                     // slot 64: pure
    virtual void vf65() = 0;                     // slot 65: pure
    virtual void vf66() = 0;                     // slot 66: pure
    virtual void vf67() = 0;                     // slot 67: pure
    virtual void vf68(vidOCCLUSION_QUERY *q) = 0; // slot 68: pure (d3dDRIVER: remove a query)
    virtual void vf69() = 0;                     // slot 69: pure
    virtual void vf70() = 0;                     // slot 70: pure
    int unk_04[66];                              // +0x04 unknown
    VtxEntry *curEntry;                          // +0x10c (selected by vf08)
    int curArg;                                  // +0x110 (selected by vf08)
    vidDRIVER_FLAGS flags;                       // +0x114 (bit 24 active, bit 26 scene begun: d3dDRIVER::vf21)
    int unk_118;                                 // +0x118 unknown
    int unk_11c;                                 // +0x11c (constant from vf17 007701a0, constant from vf17 0079b1b0)
    int unk_120[6];                              // +0x120 unknown
    int prevCount[2];                            // +0x138 (copied from count by d3dDRIVER::vf21)
    int count[2];                                // +0x140 (zeroed each frame by d3dDRIVER::vf21)
    int unk_148[28];                             // +0x148 unknown
    int entrySize;                               // +0x1b8 (bytes per entry)
    int unk_1bc;                                 // +0x1bc unknown
    unsigned char *entries;                      // +0x1c0 (entrySize bytes each)
    int unk_1c4[54];                             // +0x1c4 unknown
    int pendingReset;                            // +0x29c (set by vf08; d3dDRIVER::vf21 calls vf50 and clears it)
};

#endif
