#ifndef TYPES_RESBREF_H
#define TYPES_RESBREF_H
#include "ResB.h"
#include "RefCounted.h"


// RefCounted base at +0x14.
struct ResBRef : ResB, RefCounted {};

#endif
