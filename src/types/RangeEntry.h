#ifndef TYPES_RANGEENTRY_H
#define TYPES_RANGEENTRY_H

// One 8-byte entry of Range::entries (+0x14), written out by Range::Clear (009350e0).
struct RangeEntry {
    int pos;                                    // +0x00: Clear seeks to pos + 2
    int value;                                  // +0x04: then writes this
};

#endif
