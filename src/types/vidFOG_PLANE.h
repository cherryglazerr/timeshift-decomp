#ifndef TYPES_VIDFOG_PLANE_H
#define TYPES_VIDFOG_PLANE_H

// One clip plane of a fog volume (0x1c bytes, vidFOG_PARAMS::planes). Name unknown.
struct vidFOG_PLANE {
    int unk_00[6];                              // +0x00
    int enabled;                                // +0x18: plane i selects FOG_VIEW_PL<i>
};

#endif
