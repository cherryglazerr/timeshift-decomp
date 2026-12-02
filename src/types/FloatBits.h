#ifndef TYPES_FLOATBITS_H
#define TYPES_FLOATBITS_H

// A float viewed as its 32 bits (the F2DW idiom of the DirectX samples: render states take
// float values as DWORDs).
union FloatBits {
    float f;
    unsigned long u;
};

inline unsigned long F2DW(float f)
{
    FloatBits b;
    b.f = f;
    return b.u;
}

#endif
