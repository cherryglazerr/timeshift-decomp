#ifndef TYPES_D3DOCCLUSION_QUERY_H
#define TYPES_D3DOCCLUSION_QUERY_H
#include "vidOCCLUSION_QUERY.h"
#include "IDirect3DQuery9.h"

// d3dOCCLUSION_QUERY (RTTI, base vidOCCLUSION_QUERY), vtable 00dbaa50. The destructor
// 007c7cf0 (releases the query) takes this on the stack (LTCG); the deleting destructor
// is 007c7cc0.
class d3dOCCLUSION_QUERY : public vidOCCLUSION_QUERY {
public:
    virtual ~d3dOCCLUSION_QUERY();              // 007c7cf0
    virtual void vf01();                        // 007c7d60
    virtual void vf02();                        // 007c7d80
    virtual int vf03();                         // 007c7da0
    virtual DWORD vf04();                       // 007c7db0

    IDirect3DQuery9 *query;                     // +0x04
    int ready;                                  // +0x08
    DWORD result;                               // +0x0c
};

#endif
