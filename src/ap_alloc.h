// Saber's C-style heap wrappers (007e4620-007e4710, next to the global operator new /
// delete wrappers at 007e45a0-007e4610). Only the free is declared so far.
// apFree is a PLACEHOLDER name: the real name is unknown. It is the C-style free at
// 007e4700 (`mov eax,[esp+4] / jmp 007f5290`), paired with the malloc 007e4620 and the
// realloc 007e4680; it is not operator delete (007e45e0) or operator delete[] (007e45f0).
#ifndef AP_ALLOC_H
#define AP_ALLOC_H

void __cdecl apFree(void *p);                   // 007e4700

#endif
