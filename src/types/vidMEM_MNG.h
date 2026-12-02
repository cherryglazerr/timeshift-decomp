// vidMEM_MNG (RTTI .?AVvidMEM_MNG@@), vtable 00db923c, no base classes. Created by gen\gen.py
// (gen9); hand-written since batch15 (slot signatures), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members unknown.
#ifndef TYPES_VIDMEM_MNG_H
#define TYPES_VIDMEM_MNG_H

struct StreamBuffer;

struct vidMEM_MNG {
    virtual ~vidMEM_MNG();                       // slot 0: 007ad270 (deleting)
    virtual void vf01() = 0;                     // slot 1: pure
    virtual void vf02() = 0;                     // slot 2: pure
    virtual void vf03(int type, StreamBuffer *buf, int offset, int size, const void *data) = 0;   // slot 3: pure (write)
    virtual void vf04() = 0;                     // slot 4: pure
    virtual int vf05(int type, int size, const void *data, int a3) = 0;   // slot 5: pure (append, returns the offset)
    virtual void vf06() = 0;                     // slot 6: pure
    virtual bool vf07(int a0) = 0;               // slot 7: pure
    virtual bool vf08(int a0, int a1) = 0;       // slot 8: pure
    virtual void vf09(int a0, int a1, int a2, int a3, int a4) = 0; // slot 9: pure
};

#endif
