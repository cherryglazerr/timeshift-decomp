#ifndef TYPES_REFHANDLE_H
#define TYPES_REFHANDLE_H

// A 4-byte handle whose destructor is 0092eed0.
struct RefHandle {
    int h;
    ~RefHandle();                               // 0092eed0
};

#endif
