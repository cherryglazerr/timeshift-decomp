// Placeholder base for the classes whose deleting destructors all call the destructor at
// 0095e780 (gen\gen.py, gen5); its vtable is unknown. Listed in data/genclasses.csv (empty
// vtable column). batch15 declared slots 0-34 as in the derived vtables 00d1f880 and
// 00d9b568 (unknown slots as void vfNN()) and the members slot 34 uses; the gen5 LTCG harness
// gets link stubs for them in src/ltcg/nogl/batch15_stubs.cpp.
#ifndef TYPES_GEN_0095E780_H
#define TYPES_GEN_0095E780_H
#include "../LookupTable.h"
#include "../LookupSlot.h"
#include "../LookupOut.h"
#include "../BlendPose.h"
#include "../LookupKey.h"

struct Gen_0095e780 {
    Gen_0095e780();                          // out of line (link stub): the LTCG harness must not inline
                                             // LookupSlot() and its g_one, which LTCG would merge with
                                             // every 1.0f literal of the link
    virtual ~Gen_0095e780();                 // 0095e780 (slot 0)
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();                     // slot 12: 0056be20
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual int vf18();                      // slot 18: number of kinds (vf27)
    virtual void vf19(int kind, LookupOut *out);   // slot 19 (Gen_00d77f38: 00460fd0)
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(int arg, LookupOut *in, BlendPose *out);   // slot 23
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual int vf27(int arg, BlendPose *out);   // slot 27: 0096ea60 (blend every kind)
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34(int key, float t);     // slot 34: 00981fb0 (select an entry)
    LookupTable *table;                      // +0x04
    int unk_08[2];                           // +0x08 unknown
    LookupSlot slotA;                        // +0x10 (set by vf34)
    LookupSlot slotB;                        // +0x28 (reset by vf34)
    // Blend entry key in at time t with weight w (0095e670, placeholder name; it finds the
    // entry in its own table first).
    void Blend(int key, float t, float w);
    // Blend slot A's entry, and with both also k's entry (00981c60, placeholder name; the third
    // argument is popped but not read).
    void ApplyKey(const LookupKey *k, int both, int unused);
};

#endif
