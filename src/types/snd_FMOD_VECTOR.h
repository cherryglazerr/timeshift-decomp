#ifndef TYPES_SND_FMOD_VECTOR_H
#define TYPES_SND_FMOD_VECTOR_H

// The vector FMOD's 3D attribute calls read and fill (00a4cb20, 00a4cb50): plain floats,
// no constructor; `= {}` zeroes a local through an integer register (`= {0}` uses xorps).
struct snd_FMOD_VECTOR {
    float x;                                    // +0x00
    float y;                                    // +0x04
    float z;                                    // +0x08
};

#endif
