#ifndef TYPES_VIDBIND_MODE_H
#define TYPES_VIDBIND_MODE_H

// A 4-byte value passed by value to vidRENDERER slot 34; built in its argument slot
// (`push ecx / mov eax,esp / mov [eax],3`), so it has a constructor. Placeholder name.
struct vidBIND_MODE {
    int mode;                                   // +0x00
    vidBIND_MODE(int m) : mode(m) {}
    vidBIND_MODE(const vidBIND_MODE &o) : mode(o.mode) {}
};

#endif
