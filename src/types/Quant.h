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
    // Code of a value to send (Range::WriteQuant 009354b0); values outside min..max clamp.
    unsigned int Quantize(float v) const
    {
        if (v < min)
            return qmin;
        if (v > max)
            return qmax;
        return (unsigned int)(v * scale + half);
    }
    // Value of a received code (Range::ReadQuant 009344c0); codes outside qmin..qmax clamp.
    float Dequant(unsigned int v) const
    {
        if (v < (unsigned int)qmin)
            return min;
        if (v > (unsigned int)qmax)
            return max;
        return v * inv + offset;
    }
};

#endif
