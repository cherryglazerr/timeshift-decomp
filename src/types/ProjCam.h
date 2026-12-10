#ifndef TYPES_PROJCAM_H
#define TYPES_PROJCAM_H

// An object with horizontal and vertical fields of view in degrees, read by the perspective
// matrix builders 009afdd0 (caller 009b16f0) and 00955ad0. Placeholder name.
struct ProjCam {
    int unk_00[83];                             // +0x00 unknown
    float fovX;                                 // +0x14c (degrees)
    float fovY;                                 // +0x150 (degrees)
};

#endif
