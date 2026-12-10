#ifndef TYPES_TABLEOBJ_H
#define TYPES_TABLEOBJ_H

struct Vec3;

// PLACEHOLDER: the polymorphic objects an ObjTable holds; TableUser::FindPoint (00962140) asks
// slot 10 whether one takes part and slot 26 for its point. Class and vtable unknown.
struct TableObj {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual int vf10();                         // slot 10
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual int vf26(Vec3 *out);                // slot 26
};

#endif
