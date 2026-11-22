#ifndef TYPES_RECORD_H
#define TYPES_RECORD_H
#include "SlotEntity.h"


// 0x6c bytes (00768390).
struct Record {
    SlotEntity *entity;                         // +0x00
    int unk_04[26];
};

#endif
