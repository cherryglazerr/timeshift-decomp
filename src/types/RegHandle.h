#ifndef TYPES_REGHANDLE_H
#define TYPES_REGHANDLE_H
#include "SharedRep.h"

// Base of the game's refcounted string (SharedRef, probably dsTSTRING<char>): a pointer
// to the shared block, without a destructor (Tracker 0092fdc0 and HandlePair 00501f90
// hold it directly and have no unwind code).
struct RegHandle {
    SharedRep *rep;                             // +0x00
    // 00402a90: points rep at the shared empty string and takes a reference (the
    // out-of-line part of the default constructor; callers clear rep first).
    void Register();
};

#endif
