#ifndef TYPES_SSLPARAM_H
#define TYPES_SSLPARAM_H

// An 8-byte pair stored in SslParamArray (sslCT_FUNC_BASE +0x34; 00910030 appends {a, 0},
// 00910060 {a, b}). Placeholder name.
struct SslParam {
    int unk_00;                                 // +0x00
    int unk_04;                                 // +0x04
};

#endif
