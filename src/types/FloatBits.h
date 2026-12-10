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

// The other way: a float kept in a 32-bit slot (DataValue::data of float values, 00993b40).
inline float DW2F(unsigned long u)
{
    FloatBits b;
    b.u = u;
    return b.f;
}

#endif
