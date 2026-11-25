#ifndef TYPES_REGSTRING_H
#define TYPES_REGSTRING_H
#include "RegHandle.h"

// A string handle returned by value: the same default constructor as SharedRef
// (rep = 0, then Register 00402a90) but no destructor, so returning one needs no
// EH "constructed" flag (cfg::CFG_MNG::vf09 007e68f0). How it relates to SharedRef
// (dsTSTRING<char>) is not known yet.
struct RegString : RegHandle {
    RegString()
    {
        rep = 0;
        Register();
    }
};

#endif
