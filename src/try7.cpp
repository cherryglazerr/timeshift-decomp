// Seventh batch: 004a3750 has the same shape as 00486790 (matched by GetA4), but returns the field at +10h.
// Original differs from 00486790 only in the last load: mov eax,[ecx+10h].

struct K {
    int   pad;
    char  flag;     // +4
    int*  p;        // +8
    int   a;        // +0Ch
    int   b;        // +10h
    bool IsEmpty() const;
    int GetB();
};

bool K::IsEmpty() const { if (p == 0) return true; return *p == 0; }

// @match 004a3750 30 GetB@K@@ K::GetB
int K::GetB() { if (flag == 0 || !IsEmpty()) return b; return 0; }
