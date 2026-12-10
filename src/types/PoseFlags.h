#ifndef TYPES_POSEFLAGS_H
#define TYPES_POSEFLAGS_H

// Flag byte of BlendPose (+0x2c): 2 offset valid, 4 rotation valid, 8 scale valid (0096dfd0).
// Set/Clear give one read-modify-write instruction each, as in the game.
struct PoseFlags {
    unsigned char bits;
    void Set(unsigned char mask) { bits |= mask; }
    void Clear(unsigned char mask) { bits &= ~mask; }
    bool Has(unsigned char mask) const { return (bits & mask) != 0; }   // test byte ptr each time (0096e100)
};

#endif
