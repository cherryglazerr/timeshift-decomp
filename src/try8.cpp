// Eighth batch: three ordinary-convention functions from the 40-byte list.
#include <string.h>

// ---- 00463880 (40 bytes) ----
// Original: push esi / mov esi,ecx / call X / mov eax,[esi+28h] / mov ecx,[eax+98h] / mov edx,[esp+8] /
//   mov eax,[ecx+edx*4+1Ch] / mov ecx,[esp+10h] / mov edx,[esp+0Ch] / mov [eax+edx*4],ecx / pop esi / ret 0Ch
// Reads: this+28h -> P; P+98h -> Q; Q+1Ch+row*4 -> row array; row array[col] = value.
struct Q { char pad[0x1c]; int* rows[1]; };
struct P { char pad[0x98]; Q* q; };
struct L {
    char pad[0x28];
    P* p;
    void Touch();
    void SetCell(int row, int col, int value);
};
// @match 00463880 40 SetCell@L@@ L::SetCell
void L::SetCell(int row, int col, int value) {
    Touch();
    p->q->rows[row][col] = value;
}

// ---- 0047eec0 (40 bytes) ----
// Original: push edi / mov edi,[esp+8] / call X / cmp [edi],25h / pop edi / jne L / test eax,eax /
//   mov eax,[esp+8] / je L2 / mov dword [eax],26h / ret 8 / L2: mov eax,[esp+8] / ret 8
extern "C" int X1();
// @match 0047eec0 40 Remap@@ Remap
int* __stdcall Remap(int* p, int* out) {
    int r = X1();
    if (*p == 0x25 && r != 0) {
        *out = 0x26;
        return out;
    }
    return out;
}

// ---- 004b0470 (40 bytes) ----
// Original: push esi / mov esi,ecx / mov ecx,[esp+8] / mov eax,[ecx] / mov [esi],eax / (eax*8 as three adds) /
//   push eax / add ecx,4 / push ecx / lea ecx,[esi+4] / push ecx / call memcpy / add esp,0Ch / mov eax,esi / pop esi / ret 4
struct M {
    int n;
    char data[1];
    M* Copy(const M* o);
};
// @match 004b0470 40 Copy@M@@ M::Copy
M* M::Copy(const M* o) {
    n = o->n;
    memcpy(data, o->data, n * 8);
    return this;
}
