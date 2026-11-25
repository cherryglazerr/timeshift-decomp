#ifndef TYPES_CGMTANG_SPACE_H
#define TYPES_CGMTANG_SPACE_H

// cgmTANG_SPACE (RTTI .?AVcgmTANG_SPACE@@, no base classes), vtable 00dc8c30. Slots 0-4
// are pure; the virtual destructor is slot 8 and frees seven buffers. Names unknown.
class cgmTANG_SPACE {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual int vf05(int a, int b);             // 008f2950
    virtual int vf06(int a, int b);             // 008f2960
    virtual int vf07(int a);                    // 008f2970
    virtual ~cgmTANG_SPACE()                    // slot 8: 008f2cc0 (deleting)
    {
        delete[] unk_04;
        delete[] unk_08;
        delete[] unk_10;
        delete[] unk_14;
        delete[] unk_18;
        delete[] unk_1c;
        delete[] unk_20;
    }

    unsigned char *unk_04;                      // +0x04
    unsigned char *unk_08;                      // +0x08
    int unk_0c;                                 // +0x0c
    unsigned char *unk_10;                      // +0x10
    unsigned char *unk_14;                      // +0x14
    unsigned char *unk_18;                      // +0x18
    unsigned char *unk_1c;                      // +0x1c
    unsigned char *unk_20;                      // +0x20
};

#endif
