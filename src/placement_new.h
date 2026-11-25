// The game's placement new (PARAM_TYPE<dsTSTRING<char>>::Construct 00415690): it has a
// null test but no unwind code, so there is no matching placement operator delete
// (the <new> pair would add an EH frame). Do not include <new> together with this.
#ifndef PLACEMENT_NEW_H
#define PLACEMENT_NEW_H
#include <stddef.h>

inline void *operator new(size_t, void *p) throw() { return p; }

#endif
