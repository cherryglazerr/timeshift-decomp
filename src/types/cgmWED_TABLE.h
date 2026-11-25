#ifndef TYPES_CGMWED_TABLE_H
#define TYPES_CGMWED_TABLE_H

// Polymorphic table object held by cgmWED_TS at +0x38 (class unknown): a count at +0x0c
// and an array of entries at +0x10, looked up through slot 3.
class cgmWED_TABLE {
public:
    virtual void vf00();
    virtual void vf01();                        // called by cgmWED_TS::vf03
    virtual void vf02();
    virtual int vf03(int a, int b);             // index for cgmWED_TS::vf06

    int unk_04[2];
    int count;                                  // +0x0c
    int *entries;                               // +0x10
};

#endif
