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

#endif
