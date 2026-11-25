#ifndef TYPES_VIDMATERIAL_PARAMS_H
#define TYPES_VIDMATERIAL_PARAMS_H

// What vidMATERIAL_DESC::params (+0x98) points at. Name unknown.
struct vidMATERIAL_PARAMS {
    int unk_00[7];                              // +0x00
    int unk_1c;                                 // +0x1c: d3dPASS_DISTORTION::vf12 tests != 0
};

#endif
