#ifndef TYPES_COLORF_H
#define TYPES_COLORF_H

// Four float colour channels (0-255 after SetARGB).
struct ColorF {
    float r;                                    // +0x00
    float g;                                    // +0x04
    float b;                                    // +0x08
    float a;                                    // +0x0c

    ColorF() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    void SetARGB(unsigned int argb);            // 005a5cc0 (x87 module)
};

#endif
