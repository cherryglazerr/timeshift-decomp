// Function 004196a0: set or clear bits in a 16-bit flags field at offset 0 of this.
// Same shape as F::SetFlag (004133b0) but with 16-bit flags.

// @match 004196a0 30 SetFlag16@H@@ H::SetFlag16
// Original: cmp [esp+8],0 / je / mov ax,[esp+4] / or [ecx],ax / ret 8 / mov edx,[esp+4] / not edx / and [ecx],dx / ret 8
struct H {
    unsigned short flags;
    void SetFlag16(unsigned short mask, int on);
};
void H::SetFlag16(unsigned short mask, int on) {
    if (on) flags |= mask; else flags &= ~mask;
}
