#ifndef TYPES_RANGE_H
#define TYPES_RANGE_H
#include "../vpad.h"
#include "RangeEntry.h"
#include "RangeChunk.h"
#include "RangePage.h"
#include "Mat4.h"
#include "Quant.h"

struct SharedRef;

// 00935760, 009350e0. A polymorphic writer-like object; slot names unknown.
struct Range {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual int vf03();                         // slot 3 (+0x0c): nonzero at the end (ReadString 009337e0)
    virtual void vf04(int a);                   // slot 4 (+0x10)
    VPAD1(a5)
    virtual void vf06(int pos);                 // slot 6 (+0x18): seek
    virtual void vf07(void *p, int size);       // slot 7 (+0x1c): raw read (00933680)
    unsigned int start;                         // +0x04 (position; compared unsigned by 00933680)
    unsigned int end;                           // +0x08 (stream length when reading)
    int count;                                  // +0x0c: entries
    int unk_10;                                 // +0x10
    RangeEntry *entries;                        // +0x14
    RangePage *page;                            // +0x18 (read buffer; 0: unbuffered)
    union {
        unsigned flags;                         // +0x1c (Clear zeroes the whole word)
        struct {
            unsigned f0 : 1, keep : 1, bit2 : 1, bit3 : 1, bit4 : 1, bit5 : 1, bit6 : 1,
                overflow : 1;                   // bit 7: a read went past the end (00933680)
        };
    };
    bool IsKeep() const { return keep; }
    bool IsBit3() const { return bit3; }
    bool IsBit4() const { return bit4; }
    bool IsBit5() const { return bit5; }        // byte-swap what is read (00933680)
    bool IsBit6() const { return bit6; }
    bool Clear();                               // 009350e0
    void Reset();                               // 00935760
    void Write(const void *p, int size, int align);   // 00934c80
    void Read(void *p, int size, int align);    // 00933680
    void WritePackedInt(int v);                 // 00934f30 (name guessed)
    void ReadPackedInt(int *v);                 // 00933960 (name guessed)
    void ReadString(char *buf, int size);       // 009337e0 (name guessed)
    void ReadSharedString(SharedRef *s);        // 00934ba0 (name guessed; length, then text)
    void ReadMatrices(Mat4 *m, int n);          // 00933850 (name guessed; rows 0-2 and 3 as Vec3)
    void ReadQuant(float *out, const Quant *q); // 009344c0 (name guessed; one byte)
    void WriteQuant(float v, const Quant *q);   // 009354b0 (name guessed; one byte)
    int WriteString(const char *s);             // 00933f60 (name guessed)
    void WriteInt(int v) { Write(&v, sizeof(v), 4); }   // apLOG_CON_CB 007e71b0
    void WriteByte(unsigned char v) { Write(&v, 1, 1); }    // 00953930
    void WriteShort(int v) { Write(&v, 2, 2); }   // 00953930 (low half of an int)
    void WriteFloat(float v) { Write(&v, sizeof(v), 4); }   // 00953930
    int PeekEnd();                              // 009341e0 (name guessed)
    // Move the position by n and seek there unless the stream is buffered (009341e0).
    void Skip(int n)
    {
        start += n;
        if (!page)
            vf06(start);
    }
    void BeginChunk(unsigned short tag, RangeChunk *c);     // 004035b0 (name guessed)
    void EndChunk(RangeChunk *c)                // 00989ca0 (inline; name guessed)
    {
        if (!IsBit4())
            entries[c->index].value = start;
        c->start = -1;
        c->index = -1;
    }
    // The empty end chunk (tag 1) after a record (009bbe40; inline, name guessed).
    void WriteEnd()
    {
        RangeChunk c;
        BeginChunk(1, &c);
        EndChunk(&c);
    }
};

#endif
