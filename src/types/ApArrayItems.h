#ifndef TYPES_APARRAYITEMS_H
#define TYPES_APARRAYITEMS_H

// Placeholder element types of ApArray instances whose callers are not reconstructed yet.
// Each 4-byte instance is written as ApArray<ApItem_<address> *>, the address being that
// instance's Insert; the pointee is only forward-declared (nothing reads through it). Rename
// each one when its owner is known (the callers are listed with each name). Instances with
// larger elements have their own headers (ApItem8_*, ApItem64_*).
struct ApItem_00913700;                         // Insert 00913700 (caller 00913880)
struct ApItem_00914cc0;                         // Insert 00914cc0 (caller 00914dd0)
struct ApItem_0091e380;                         // Insert 0091e380 (caller 0091ebb0)
struct ApItem_00922250;                         // Insert 00922250 (caller 00922660)
struct ApItem_00926a50;                         // Insert 00926a50 (no direct caller found)
struct ApItem_0099fb10;                         // Insert 0099fb10 (caller 009a05a0)
struct ApItem_009366e0;                         // Insert 009366e0 (caller 00936a80)
struct ApItem_009367d0;                         // Insert 009367d0 (caller 00936b30)
struct ApItem_00947b10;                         // Insert 00947b10 (caller 00948ee0)
struct ApItem_00948200;                         // Insert 00948200 (callers 00948960, 009489e0, 00948bc0)
struct ApItem_008fb270;                         // Insert 008fb270 (callers 008fc870, 008fccd0)
struct ApItem_0095f710;                         // Insert 0095f710 (caller 0095fba0)
struct ApItem_00964a90;                         // Insert 00964a90 (caller 009650e0)
struct ApItem_0097b380;                         // Insert 0097b380 (caller 0097c5f0)
struct ApItem_00980940;                         // Insert 00980940 (caller 00980db0)
struct ApItem_00980a30;                         // Insert 00980a30 (callers 00981390, 00981590, 00981610)
struct ApItem_00983c20;                         // Insert 00983c20 (callers 00983de0, 00983f50)
struct ApItem_00991340;                         // Insert 00991340 (caller 00991710)
struct ApItem_009a67e0;                         // Insert 009a67e0 (caller 009a6900)
struct ApItem_009ab200;                         // Insert 009ab200 (caller 009ab340)
struct ApItem_009b92d0;                         // Insert 009b92d0 (caller 009b9a10)
struct ApItem_009bc250;                         // Insert 009bc250 (caller 009bc4c0)
struct ApItem_004ebb70;                         // ReArray<...>::Resize 004ebb70 (callers 004eb8f0,
                                                // 004ebc40, 004ec0b0, 0072f610)

#endif
