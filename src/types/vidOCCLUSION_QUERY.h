#ifndef TYPES_VIDOCCLUSION_QUERY_H
#define TYPES_VIDOCCLUSION_QUERY_H
#include "WinTypes.h"

// vidOCCLUSION_QUERY (RTTI, no base classes), vtable 00dbaa38. Slots 1-4 are pure.
class vidOCCLUSION_QUERY {
public:
    virtual ~vidOCCLUSION_QUERY() {}            // slot 0: 007c7c80 (deleting)
    virtual void vf01() = 0;                    // slot 1: begin
    virtual void vf02() = 0;                    // slot 2: end
    virtual int vf03() = 0;                     // slot 3: result ready
    virtual DWORD vf04() = 0;                  // slot 4: result
};

#endif
