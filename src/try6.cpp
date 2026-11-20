// Sixth batch: four more guesses for 00486790 (30 bytes).
// Original: cmp byte [ecx+4],0 / je ret_field / mov eax,[ecx+8] / test eax,eax / je ret_0 /
//           cmp dword [eax],0 / sete al / test al,al / je ret_field / ret_0: xor eax,eax / ret /
//           ret_field: mov eax,[ecx+0Ch] / ret
// The compiler turned our earlier guesses into "cmp / jne" (25 bytes). The original builds a bool
// with "sete" first, so these variants try a named bool, and bool-returning helpers with two exits.

struct J {
    int   pad;
    char  flag;     // +4
    int*  p;        // +8
    int   a;        // +0Ch
    bool IsEmpty() const;
    bool HasValue() const;
    int GetA3();
    int GetA4();
    int GetA5();
    int GetA6();
};

bool J::IsEmpty() const { if (p == 0) return true; return *p == 0; }
bool J::HasValue() const { return p != 0 && *p != 0; }

// @match 00486790 30 GetA3@J@@ J::GetA_v3
int J::GetA3() {
    if (flag == 0) return a;
    if (p != 0) { bool z = (*p == 0); if (!z) return a; }
    return 0;
}

// @match 00486790 30 GetA4@J@@ J::GetA_v4
int J::GetA4() { if (flag == 0 || !IsEmpty()) return a; return 0; }

// @match 00486790 30 GetA5@J@@ J::GetA_v5
int J::GetA5() { if (flag == 0 || HasValue()) return a; return 0; }

// @match 00486790 30 GetA6@J@@ J::GetA_v6
int J::GetA6() {
    if (flag == 0) return a;
    int z = 1;
    if (p != 0) z = (*p == 0);
    if (z == 0) return a;
    return 0;
}
