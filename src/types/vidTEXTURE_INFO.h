#ifndef TYPES_VIDTEXTURE_INFO_H
#define TYPES_VIDTEXTURE_INFO_H

// What vidTEXTURE::info (+0x14) points at. Name unknown.
struct vidTEXTURE_INFO {
    unsigned char flags;                        // +0x00: bit 0 = uncompressed normal map (d3dPASS_DISTORTION::vf12)
};

#endif
