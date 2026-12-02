#ifndef TYPES_IDIRECT3DSURFACE9_H
#define TYPES_IDIRECT3DSURFACE9_H

// d3d9.h IDirect3DSurface9, only the slots used so far (COM methods are __stdcall).
struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(const void *iid, void **out);   // slot 0
    virtual unsigned long __stdcall AddRef();                             // slot 1
    virtual unsigned long __stdcall Release();                            // slot 2
};

#endif
