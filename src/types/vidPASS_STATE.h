#ifndef TYPES_VIDPASS_STATE_H
#define TYPES_VIDPASS_STATE_H

// Argument 3 of vidPASS slots 12, 13, 18 and 20: the render state a pass fills in.
// Name unknown.
struct vidPASS_STATE {
    unsigned char unk_00[3];                    // +0x00
    signed char layer;                          // +0x03: index into vidPASS_SURFACE::layers
};

#endif
