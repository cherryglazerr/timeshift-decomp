#ifndef TYPES_D3DRENDERSTATETYPE_H
#define TYPES_D3DRENDERSTATETYPE_H

// D3D9 render states and values (d3d9types.h) used by the d3dDRIVER render-state slots of
// batch19. batch15.cpp keeps its own list of the depth states.
enum {
    D3DRS_FILLMODE = 8,
    D3DRS_COLORWRITEENABLE = 168
};

enum {
    D3DFILL_POINT = 1,
    D3DFILL_WIREFRAME = 2,
    D3DFILL_SOLID = 3
};

#endif
