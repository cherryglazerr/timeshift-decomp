#ifndef TYPES_REFHANDLE92_H
#define TYPES_REFHANDLE92_H

struct RefHandle92Rep;

// PLACEHOLDER: a counted handle {rep} whose members are out of line in the 0092xxxx module:
// constructor 0092d660 (rep = 0), destructor 0092eed0 (releases through 0092eca0 when set),
// assignment 0092eee0 (adds a reference to the source rep and to its +0x24, releases the old).
// L +0xc0 holds one (L::UnshareAll 00960730 resets it).
struct RefHandle92 {
    RefHandle92Rep *rep;                        // +0x00
    RefHandle92();                              // 0092d660
    ~RefHandle92();                             // 0092eed0
    RefHandle92 &operator=(const RefHandle92 &o);   // 0092eee0
};

#endif
