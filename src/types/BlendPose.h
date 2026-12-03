#ifndef TYPES_BLENDPOSE_H
#define TYPES_BLENDPOSE_H
#include "Vec3.h"

// A 48-byte pose that Gen_0095e780::vf27 (0096ea60) accumulates: built by 0045bf70 (1, then
// g_baseDir), blended in with a weight by 0045bfe0. Placeholder name.
struct BlendPose {
    float unk_00;                               // +0x00 (1 after construction)
    Vec3 unk_04;                                // +0x04 (g_baseDir after construction)
    int unk_10[7];                              // +0x10 unknown
    unsigned char unk_2c;                       // +0x2c (cleared by Gen_0095e780::vf27)
    unsigned char unk_2d;                       // +0x2d unknown (single bytes, not an array: a char
    unsigned char unk_2e;                       // +0x2e  array in a local gives it a /GS cookie,
    unsigned char unk_2f;                       // +0x2f  which 0096ea60 has not)
    BlendPose();                                // 0045bf70
    void Blend(const BlendPose *p, float w);    // 0045bfe0 (placeholder name)
};

#endif
