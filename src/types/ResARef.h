#ifndef TYPES_RESAREF_H
#define TYPES_RESAREF_H
#include "ResA.h"
#include "RefCounted.h"


// RefCounted base at +4.
struct ResARef : ResA, RefCounted {};

#endif
