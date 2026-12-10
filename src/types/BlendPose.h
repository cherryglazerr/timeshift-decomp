#ifndef TYPES_BLENDPOSE_H
#define TYPES_BLENDPOSE_H
#include "Vec3.h"
#include "Vec4.h"
#include "PoseFlags.h"

// A 48-byte pose that Gen_0095e780::vf27 (0096ea60) accumulates: built by 0045bf70 (1, then
// g_baseDir), blended in with a weight by 0045bfe0. Placeholder name. Flag bits (+0x2c, from
// 0096dfd0): 2 offset valid, 4 rotation valid, 8 scale valid.
struct BlendPose {
    float unk_00;                               // +0x00 (1 after construction)
    Vec3 unk_04;                                // +0x04 (g_baseDir after construction; negated
                                                // by Invert)
    Vec3 scale;                                 // +0x10 (inverted by Invert)
    Vec4 rot;                                   // +0x1c (copied by Invert, then 006275f0)
    PoseFlags flags;                            // +0x2c (cleared by Gen_0095e780::vf27)
    unsigned char unk_2d;                       // +0x2d unknown (single bytes, not an array: a char
    unsigned char unk_2e;                       // +0x2e  array in a local gives it a /GS cookie,
    unsigned char unk_2f;                       // +0x2f  which 0096ea60 has not)
    BlendPose();                                // 0045bf70
    void Blend(const BlendPose *p, float w);    // 0045bfe0 (placeholder name)
    void Invert(BlendPose *out) const;          // 0096dfd0 (placeholder name)
    void Scale(float w);                        // 0096e100 (placeholder name; valid parts only)
};

#endif
