#ifndef TYPES_SSLLEX_H
#define TYPES_SSLLEX_H

// The token the lexer has just read (sslLEX +0x08). Placeholder layout; only the text is used.
struct sslLEX_TOKEN {
    int unk_00[3];                              // +0x00 unknown
    char text[1];                               // +0x0c (NUL-terminated, length unknown)
};

// sslLEX (RTTI .?AVsslLEX@@), vtable 00d19c6c, 3 slots: the script lexer.
struct sslLEX {
    virtual ~sslLEX();                          // slot 0: 008f8670
    virtual void vf01();                        // slot 1: 00906670
    virtual void vf02();                        // slot 2: 00905e40 (classify the token)
    int type;                                   // +0x04 (token type: 3-26 keywords, 0x21 boolean)
    sslLEX_TOKEN *token;                        // +0x08
    int ival;                                   // +0x0c
    float fval;                                 // +0x10
};

#endif
