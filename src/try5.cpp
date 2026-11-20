// Fifth batch. Of ten functions pasted, only these two have an ordinary calling convention.
// They are the same shape: return a field unless a flag is set and a pointer is non-null/zero.
// Original (00486790, 30 bytes):
//   cmp byte [ecx+4],0 / je ret_field / mov eax,[ecx+8] / test eax,eax / je ret_0 /
//   cmp dword [eax],0 / sete al / test al,al / je ret_field / ret_0: xor eax,eax / ret /
//   ret_field: mov eax,[ecx+0Ch] / ret
// The "sete al / test al,al" suggests the compare was stored as a bool first, so two variants
// are tried for each function: a plain one (1) and one with a helper returning a bool (2).

struct J {
    int   pad;
    char  flag;     // +4
    int*  p;        // +8
    int   a;        // +0Ch
    int   b;        // +10h
    int GetA1();
    int GetA2();
    int GetB1();
    int GetB2();
};

static bool IsZero(const int* x) { return *x == 0; }

// @match 00486790 30 GetA1@J@@ J::GetA_v1
// @match 00486790 30 GetA2@J@@ J::GetA_v2
int J::GetA1() { if (flag == 0 || (p != 0 && *p != 0)) return a; return 0; }
int J::GetA2() { if (flag == 0 || (p != 0 && !IsZero(p))) return a; return 0; }

// @match 004a3750 30 GetB1@J@@ J::GetB_v1
// @match 004a3750 30 GetB2@J@@ J::GetB_v2
int J::GetB1() { if (flag == 0 || (p != 0 && *p != 0)) return b; return 0; }
int J::GetB2() { if (flag == 0 || (p != 0 && !IsZero(p))) return b; return 0; }
