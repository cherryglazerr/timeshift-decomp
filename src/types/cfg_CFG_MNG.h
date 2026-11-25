#ifndef TYPES_CFG_CFG_MNG_H
#define TYPES_CFG_CFG_MNG_H
#include "SharedRef.h"
#include "RegString.h"

namespace cfg {

// cfg::CFG_MNG (RTTI .?AVCFG_MNG@cfg@@, no base classes), vtable 00dbc588. Config
// manager interface: slots 0-2 pure, the rest default stubs. Names unknown.
class CFG_MNG {
public:
    virtual int vf00() = 0;                     // slot 0
    virtual int vf01() = 0;                     // slot 1
    virtual int vf02() = 0;                     // slot 2
    virtual int vf03(int a);                    // 007e6880
    virtual void vf04();                        // 007e6890
    virtual void vf05(int a);                   // 007e68a0
    virtual int vf06(SharedRef name, int a);    // 007e68b0 (string by value)
    virtual int vf07();                         // 007e68d0
    virtual int vf08();                         // 007e68e0
    virtual RegString vf09();                   // 007e68f0 (no destructor: no EH flag)
    virtual void vf10(int a);                   // 007e6910
    virtual void vf11(int a);                   // 007e6920
    virtual ~CFG_MNG();                         // slot 12: 007e6ae0 (deleting), 007e6b00
};

}

#endif
