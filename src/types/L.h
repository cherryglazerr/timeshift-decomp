#ifndef TYPES_L_H
#define TYPES_L_H
#include "ResHolder.h"
#include "LFlags.h"
#include "Vec3.h"
#include "LScene.h"
#include "RefHandle92.h"

struct FaceVerts;


// 00463880
struct L {
    unsigned int unk_00;                        // +0x00 (bits 2-5 cleared by 009730f0; bit 19
                                                // marks nodes counted by 00970d00)
    unsigned int marks;                         // +0x04 (ORed by MarkIf 009444c0)
    int unk_08;                                 // +0x08
    LFlags flags;                               // +0x0c
    int unk_10;
    int unk_14;                                 // +0x14 (cleared by ReleaseData; vertex count for
                                                // 00989e90)
    char *name;                                 // +0x18 (shared while flags bit 7 is set;
                                                // UnshareName 00984bb0 copies it)
    LFlags flags2;                              // +0x1c (bit 18 cleared by SetMode 00944400)
    int unk_20[2];                              // +0x20
    ResHolder *p;                               // +0x28
    L *next;                                    // +0x2c (circular list of siblings)
    L *prev;                                    // +0x30
    L *parent;                                  // +0x34 (its children points at one of the ring)
    L *children;                                // +0x38 (first child)
    int unk_3c[12];                             // +0x3c
    Vec3 center;                                // +0x6c (mean of the flagged nodes, 00970d00)
    int unk_78[17];                             // +0x78
    LScene *scene;                              // +0xbc
    RefHandle92 unk_c0;                         // +0xc0 (reset by UnshareAll 00960730)
    short sceneIndex;                           // +0xc4 (index in scene->nodes, < 0 when none)
    short unk_c6;                               // +0xc6 (-1 after Detach)
    void Touch();
    void Detach();                              // 00960040 (placeholder name)
    int UnshareAll();                           // 00960730 (placeholder name)
    int UnshareName();                          // 00984bb0 (placeholder name; first step of UnshareAll)
    int AllocName(int len);                     // 009847f0 (placeholder name; a new name block)
    int Unshare985770();                        // 00985770 (placeholder name; after the rows)
    int Unshare9606d0();                        // 009606d0 (placeholder name; last step)
    void SetCell(int row, int col, int value);
    void ReleaseData();                         // 00984f40 (placeholder name)
    void ReleaseBufSet();                       // 009730f0 (placeholder name)
    void ReleaseBuf(unsigned int i);            // 00985310 (placeholder name)
    void ReleaseRow4();                         // 009858f0 (placeholder name)
    void ReleaseRow(unsigned int i);            // 00985570 (placeholder name; rows 0-2)
    void ReleaseRow5(unsigned int i);           // 00985b80 (placeholder name; rows 5 + i)
    int ShareRow4(L *src, int n);               // 00985a50 (placeholder name)
    int ResizeRow(unsigned int i, int n);       // 009854b0 (placeholder name; rows 0-2)
    int ResizeA4(int n);                        // 00984920 (placeholder name)
    int ResizeRow3(int n);                      // 00984ea0 (placeholder name)
    int ShareRow3(L *src, int n);               // 00985090 (placeholder name)
    int ResizeFaces(int n);                     // 00985150 (placeholder name)
    int ResizeRow4(int n);                      // 00985870 (placeholder name)
    int ResizeRow5(unsigned int i, int n);      // 00985b00 (placeholder name)
    int UnshareRow3();                          // 00984fe0 (placeholder name)
    int UnshareRow4();                          // 00985990 (placeholder name)
    int UnshareRow5(unsigned int i);            // 00985c30 (placeholder name)
    int ShareRow5(unsigned int i, L *src, int n);   // 00985d00 (placeholder name)
    int ShareBuf(unsigned int i, L *src, int n);    // 009853d0 (placeholder name)
    int ResizeBuf(unsigned int i, int n);       // 00985dc0 (placeholder name)
    int UnshareFaces();                         // 00985230 (placeholder name)
    int UnshareRow(unsigned int i);             // 00985630 (placeholder name; rows 0-2)
    int UnshareBuf(unsigned int i);             // 00985ec0 (placeholder name; blocks 0-4)
    int UnshareBufSet();                        // 00974060 (placeholder name; BoundsOwner::bufSet)
    void GetFaceVerts(int face, FaceVerts *out);    // 00961320 (placeholder name)
    void SetRow(unsigned int i, int *row);      // 00967060 (placeholder name; Touch, rows[i])
    int ShareRow(unsigned int i, L *src, int n);    // 009856e0 (placeholder name; rows 0-2)
    void GetBounds(Vec3 *mn, Vec3 *mx);         // 00949ad0 (placeholder name; BoundsOwner's short bounds)
    void SetMode(unsigned char mode);           // 00944400 (placeholder name; ResHolder::unk_b5, recursive)
    // OR mask (with 0x1000 added when it has 0x10000) into marks of this mesh and every child
    // that pred accepts (all when pred is 0); 009444c0 (placeholder name).
    void MarkIf(unsigned int mask, int (__fastcall *pred)(L *l, int a));
    void SetRow5(unsigned int i, int *row);     // 00949a40 (placeholder name; Touch, rows[5 + i])
    void SetBuf(unsigned int i, void *buf);     // 00949a70 (placeholder name; Touch, bufs[i])
    int TestFormat(unsigned short mask);        // 0056fba0 (placeholder name; BoundsOwner::format & mask)
    void GetPoint(int i, Vec3 *out, int a);     // 0094c260 (placeholder name)
    void SetPosition(int i, const Vec3 *v);     // 00949bd0 (placeholder name; rows[3], packed or not)
    void GetNormal(int i, Vec3 *out);           // 0094c2b0 (placeholder name)
    bool IsBit1() const { return (flags.bits >> 1) & 1; }
    bool IsBit4() const { return (flags.bits >> 4) & 1; }
    bool IsBit6() const { return (flags.bits >> 6) & 1; }
    bool IsBit28() const { return (flags.bits >> 28) & 1; }
};

#endif
