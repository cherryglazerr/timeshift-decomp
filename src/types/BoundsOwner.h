#ifndef TYPES_BOUNDSOWNER_H
#define TYPES_BOUNDSOWNER_H
#include "QBufSet.h"
#include "vidSTREAM_TABLE.h"
#include "m3dBOX.h"

// The mesh data table reached from ResHolder (L's p, +0x98; 00463880), 0x90 bytes, not
// polymorphic; constructor 00984ac0 (L::EnsureP 00984c20 creates it with new). From +0x08 it is
// a table of owned blocks, freed one by one by the L release functions (00984f40, 00985310,
// 00985570, 009858f0, 00985b80, 009730f0). The same layout as OdqMeshData (rows = streams; not
// merged yet). Placeholder name. Merged from Q (housekeeping 2026-12-11).
struct BoundsOwner {
    vidSTREAM_TABLE *streamTable;               // +0x00 (as OdqMeshData::streamTable; Rec1cSum)
    unsigned short *indices;                    // +0x04: 3 per face (L::ResizeFaces 00985150)
    void *bufs[5];                              // +0x08 (00985310)
    int *rows[10];                              // +0x1c (rows[3] freed by L::ReleaseData; rows[3]
                                                // positions, stride 12 or 8 by format bit 0;
                                                // rows[4] normals, 12 or 4 by bit 1; rows[5 + i]
                                                // 16 or 4 by bit 7 + i)
    QBufSet *bufSet;                            // +0x44 (009730f0)
    int unk_48;                                 // +0x48 (0 after construction)
    m3dBOX bounds;                              // +0x4c (min = max = g_baseDir after construction)
    unsigned short format;                      // +0x6c (as OdqMeshData::streamMask)
    unsigned char unk_6e;                       // +0x6e unknown
    unsigned char unk_6f;                       // +0x6f unknown
    int unk_70[2];                              // +0x70 unknown
    unsigned short unk_78[5];                   // +0x78: per block (L::ShareBuf 009853d0; the
                                                // constructor zeroes it as two dwords and a word)
    short boundsMin[3];                         // +0x82 (L::GetBounds 00949ad0; 0 after construction)
    short boundsMax[3];                         // +0x88 (1 after construction)
    unsigned char unk_8e;                       // +0x8e
    unsigned char unk_8f;                       // +0x8f unknown
    BoundsOwner();                              // 00984ac0
    bool IsFormat0() const { return (format & 1) != 0; }
    bool IsFormat1() const { return (format >> 1) & 1; }
    bool HasFormat(unsigned short bits) const { return (format & bits) != 0; }
};

#endif
