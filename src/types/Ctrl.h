#ifndef TYPES_CTRL_H
#define TYPES_CTRL_H
#include "CtrlBase.h"


struct Ctrl : virtual CtrlBase {
    virtual void Own();
};

#endif
