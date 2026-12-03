#ifndef TYPES_VIDDRIVER_FLAGS_H
#define TYPES_VIDDRIVER_FLAGS_H

// vidDRIVER::flags (+0x114). Bit 24: driver active; bit 26: scene begun (d3dDRIVER::vf21);
// bits 4, 8, 9, 25 tested by vidDRIVER::vf08 (meanings unknown).
// Set through its own inline helper: the game keeps the read-modify-write after the stores
// that precede it in source (d3dDRIVER::vf21), where |= on a plain member is moved earlier.
struct vidDRIVER_FLAGS {
    unsigned int bits;                          // +0x00
    bool IsActive() const { return (bits >> 24) & 1; }
    bool IsSceneBegun() const { return (bits >> 26) & 1; }
    bool Bit4() const { return (bits >> 4) & 1; }
    bool Bit8() const { return (bits >> 8) & 1; }
    bool Bit9() const { return (bits >> 9) & 1; }
    bool Bit25() const { return (bits >> 25) & 1; }
    bool Bit30() const { return (bits >> 30) & 1; }      // d3dDRIVER::vf02: depth textures wanted
    void Set(unsigned int mask) { bits |= mask; }
    void Clear(unsigned int mask) { bits &= ~mask; }
};

#endif
