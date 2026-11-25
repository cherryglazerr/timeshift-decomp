#ifndef TYPES_CON_CONSOLE_CALLBACK_H
#define TYPES_CON_CONSOLE_CALLBACK_H
#include "SharedRef.h"

namespace con {

// con::CONSOLE_CALLBACK (RTTI .?AVCONSOLE_CALLBACK@con@@, no base classes), vtable
// 00dbc688; apLOG_CON_CB derives from it. Slot 2 (007e9c30) registers the callback
// under its name. Names unknown.
class CONSOLE_CALLBACK {
public:
    virtual ~CONSOLE_CALLBACK() {}              // slot 0: 007e9be0 (deleting)
    virtual void vf01();                        // 004f9c80
    virtual void vf02();                        // 007e9c30
    virtual void vf03();                        // 004f9c90
    virtual void vf04(int a);                   // 004f9ca0
    virtual int vf05(int a, int b, int c, int d);   // 007e9b20
    virtual int vf06(int a);                    // 004f9cb0

    SharedRef name;                             // +0x04
};

}

#endif
