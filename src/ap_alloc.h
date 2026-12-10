// Saber's C-style heap wrappers (007e4620-007e4710, next to the global operator new /
// delete wrappers at 007e45a0-007e4610).
// apFree is a PLACEHOLDER name: the real name is unknown. It is the C-style free at
// 007e4700 (`mov eax,[esp+4] / jmp 007f5290`), paired with the malloc 007e4620 and the
// realloc 007e4680; it is not operator delete (007e45e0) or operator delete[] (007e45f0).
#ifndef AP_ALLOC_H
#define AP_ALLOC_H

void __cdecl apFree(void *p);                   // 007e4700
// 007e4620, PLACEHOLDER name: size 0 becomes 1. Callers push two more zeros (probably a
// source file and line in debug builds); the body reads only the size.
void *__cdecl apMalloc(unsigned int size, const char *file, int line);
// 007e4680, PLACEHOLDER name: a null block is apMalloc, size 0 frees; the two trailing
// arguments are zeros at every call, as for apMalloc.
void *__cdecl apRealloc(void *p, unsigned int size, const char *file, int line);
// 007e4730, PLACEHOLDER name: strdup on the allocator (null for a null string; strlen + 1
// bytes from 007f4eb0), with the same two trailing zeros at its callers.
char *__cdecl apStrDup(const char *s, const char *file, int line);
// 007e45c0: the operator new form most plain modules call, with the same two trailing zeros
// (`push 0 / push 0 / push size`, RecSetOwner::Use 009519c0); the body reads only the size.
// Used as `new (0, 0) T`.
void *__cdecl operator new(unsigned int size, const char *file, int line);
// 007e45f0: operator delete[]. Declared because the game's headers declare it: with the
// declaration visible, cl calls it for `delete[]` of a POD array (BlockPool::Reset 009b98b0);
// without it, cl calls the scalar operator delete (007e45e0).
void __cdecl operator delete[](void *p);

#endif
