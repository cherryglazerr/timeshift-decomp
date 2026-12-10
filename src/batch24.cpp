// Batch 24: functions of 100-400 bytes in plain modules, each started from tools\brief.py.
#include <string.h>
#include "ap_alloc.h"
#include "types/BlockRec32.h"
#include "types/SlotReset18.h"
#include "types/vidLAYER_LIST.h"
#include "types/ReorderOwner.h"
#include "types/Vec3.h"
#include "types/Vec4.h"
#include "types/ItemListOwner.h"
#include "types/ObjArray.h"
#include "types/ObjItem12_00973ab0.h"
#include "types/Mat4.h"

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// The other two ReorderOwner::Permute instances (batch23 has the 4- and 8-byte ones; element
// types guessed from their sizes).
// @match 00941b30 151 ??$Permute@UVec3@@@ReorderOwner@@ ReorderOwner::Permute<Vec3>
template void ReorderOwner::Permute<Vec3>(const ApArray<unsigned short> *, Vec3 *);

// @match 00941ff0 157 ??$Permute@UVec4@@@ReorderOwner@@ ReorderOwner::Permute<Vec4>
template void ReorderOwner::Permute<Vec4>(const ApArray<unsigned short> *, Vec4 *);

// @match 00963430 121 ?Clear@BlockRec32List@@ BlockRec32List::Clear
void BlockRec32List::Clear()
{
    if (count) {
        for (int i = 0; i < count; i++) {
            if (data[i].unk_00)
                apFree(data[i].unk_00);
            if (data[i].unk_0c)
                apFree(data[i].unk_0c);
            if (data[i].unk_14)
                apFree(data[i].unk_14);
            if (data[i].unk_18)
                apFree(data[i].unk_18);
        }
        count = 0;
    }
}

// (near, parked; scratch builds only) the first loop and the stores match; in the second loop the
// game computes the element address and then loads the block (`add eax, ebx / mov eax, [eax]`)
// where cl folds it into `mov ecx, [ebx + eax]` (as the 00780670 wall); a pointer local, an inline
// Free member and an explicit destructor call all fold. The game also pops edi after three of the
// count stores.
// 009a28e0 134 Owner18::Reset
void Owner18::Reset()
{
    for (int i = 0; i < slotCount; i++) {
        Slot18 &s = slots[i];
        s.unk_00 = s.unk_02 = s.unk_04 = s.unk_0a = s.unk_06 = s.unk_08 = s.unk_0e = s.unk_10 =
            s.unk_0c = s.unk_0d = 0xff;
    }
    for (int j = 0; j < blockCount; j++)
        apFree(blocks[j].block);
    blockCount = 0;
    slotCount = 0;
    unk_3c = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_34 = 0;
}

// @match 0093d220 102 ?Remove@vidLAYER_LIST@@ vidLAYER_LIST::Remove
void vidLAYER_LIST::Remove(int kind)
{
    int i = IndexOf(kind);
    if (i != -1) {
        memmove(&items[i], &items[i + 1], (count - i - 1) * sizeof(vidLAYER));
        count--;
    }
}

// @match 0092c7a0 157 ?Mat4NearlyEqual@@ Mat4NearlyEqual
// Rows 0-3, columns 0-2 equal within a relative tolerance of 1e-4 (at least 1e-5). Placeholder
// name; __fastcall (reads ecx and edx on entry, plain ret).
bool __fastcall Mat4NearlyEqual(const Mat4 *a, const Mat4 *b)
{
    int diff = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float tol = FAbs(a->m[i][j]) * 0.0001f;
            if (tol < 1e-5f)
                tol = 1e-5f;
            if (FAbs(a->m[i][j] - b->m[i][j]) > tol) {
                diff = 1;
                goto done;
            }
        }
    }
done:
    return diff == 0;
}

// @match 0098bf80 144 ?Clear@ItemListOwner@@ ItemListOwner::Clear
void ItemListOwner::Clear()
{
    for (int i = 0; i < count; i++) {
        if (items) {
            items[i]->vf03();
            delete items[i];
        }
    }
    if (items && count) {
        apFree(items);
        items = 0;
        count = 0;
    }
    delete unk_b8;
    unk_b8 = 0;
}

// (near, parked; scratch builds only) the third array template (src/types/ObjArray.h): every
// instruction matches but the element-address load in the destroy loops (`add eax, edi /
// mov eax, [eax]` in the game, folded by cl), as in Owner18::Reset above.
// 00971740 68 ObjArray<ObjItem12_00973ab0>::Truncate
// 00973ab0 159 ObjArray<ObjItem12_00973ab0>::Resize
template void ObjArray<ObjItem12_00973ab0>::Truncate(int);
template void ObjArray<ObjItem12_00973ab0>::Resize(int);
