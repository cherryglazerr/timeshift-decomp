#ifndef TYPES_VIDDEFINE_H
#define TYPES_VIDDEFINE_H

// Shader define kinds (vidDEFINE::kind): which shader stages compile with the define.
enum {
    VIDDEF_VS = 1,
    VIDDEF_PS = 2,
    VIDDEF_VS_PS = 3
};

// One named shader define of a vidDEFINE_SET (8 bytes). Constructor 007a5ec0 (not in
// data/status.csv).
struct vidDEFINE {
    const char *name;                           // +0x00
    int kind;                                   // +0x04: VIDDEF_VS / VIDDEF_PS bits

    vidDEFINE();                                // 007a5ec0
    vidDEFINE &operator=(const vidDEFINE &o)
    {
        name = o.name;
        kind = o.kind;
        return *this;
    }
};

#endif
