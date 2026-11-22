#ifndef TYPES_QUANTTABLE_H
#define TYPES_QUANTTABLE_H
#include "Quant.h"


// The network quantisation table; one global instance at 01096c70 (00630890, 00630b00).
struct QuantTable {
    Quant pos, ang, vel;
    QuantTable();
    void Setup();
};

#endif
