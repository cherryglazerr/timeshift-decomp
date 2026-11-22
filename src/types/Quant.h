#ifndef TYPES_QUANT_H
#define TYPES_QUANT_H

// One quantisation range of the network quantisation table (00630b00).
struct Quant {
    float min, max;
    int qmin, qmax;
    float half, scale, offset, inv;
    Quant() : min(0), max(0), qmin(0), qmax(0), half(0), scale(0), offset(0), inv(0) {}
    void Init(float mn, float mx, int bits)
    {
        min = mn;
        max = mx;
        qmin = 0;
        qmax = (1 << bits) - 1;
        half = qmax * 0.5f;
        scale = half / mx;
        offset = mn;
        inv = mx / half;
    }
};

#endif
