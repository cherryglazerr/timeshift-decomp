// Placeholder base for the classes whose deleting destructors all call the destructor at
// 009937d0 (gen\gen.py, gen6); its vtable is unknown. Listed in data/genclasses.csv (empty
// vtable column). batch15 declared the slots before the destructor (slot 3 in the derived
// vtables 00d1fc8c-00d1fd4c): slot 1 compares two values (0x100 = not comparable), slot 2
// tests a kind. These are value types of the data system; members unknown.
#ifndef TYPES_GEN_009937D0_H
#define TYPES_GEN_009937D0_H

struct DataValue;

struct Gen_009937d0 {
    virtual void vf00();                     // slot 0
    virtual int vf01(DataValue *a, DataValue *b);   // slot 1: compare (-1, 0, 1; 0x100 not comparable)
    virtual int vf02(int kind);              // slot 2: is of kind
    virtual ~Gen_009937d0();                 // 009937d0 (slot 3)
};

#endif
