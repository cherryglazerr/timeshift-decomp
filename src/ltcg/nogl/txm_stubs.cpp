// Link stubs for src/ltcg/txm_texture_gl.cpp and src/txm_texture.cpp, compiled WITHOUT /GL
// (listed in src/ltcg/nogl.txt). Not part of any comparison.
#include "../../types/SharedRef.h"
#include "../../types/txmIMAGE.h"
#include "../../types/txmTEXTURE.h"
#include "../../types/txmDESC.h"

static txmIMAGE s_txmImage;
static SharedRep s_txmEmpty;

void txmIMAGE::Release() { unk_00 = 0; }                                 // 00999700
void txmIMAGE::Prepare() { unk_00 = 1; }                                 // 00999880
txmIMAGE *txmIMAGE::Clone() { return &s_txmImage; }                      // 0099c9a0

// 00983910 and 009989f0 take their arguments in ecx/edx (LTCG conventions in the game).
int __fastcall FindTextureFile(const char *dir, const char *path, const char *ext, char *out)
{
    out[0] = path[0] + ext[0];
    return dir[0];
}

int __fastcall IsBlockFormat(int format) { return format & 8; }

SharedRef StrFormat(const char *fmt, ...)                                  // 009ca6f0
{
    SharedRef r;
    r.rep = &s_txmEmpty;
    s_txmEmpty.refs += 2 + fmt[0];
    return r;
}

int __fastcall ReadTextureFile(const char *dir, const char *path, const char *ext, char *out, int z)
{                                                                        // 00992d90
    out[0] = path[0] + dir[0] + ext[0];
    return z;
}

int __fastcall ParseTextureDesc(const char *text, txmDESC *d)              // 0099c890
{
    d->unk_00 = text[0];
    return d->unk_04;
}

short g_textureCount;                                                     // 01033a78
int __fastcall FileExists(const char *path) { return path[0]; }          // 0099e110
txmIMAGE *txmTEXTURE::LoadImage(int keep, int b) { return keep + b ? image : 0; }   // 00764020
txmIMAGE *txmTEXTURE::LoadCube(const char *path, int keep) { return path[0] && keep ? image : 0; }  // 007641b0
int HashName(const SharedRef *s) { return s->rep->length; }              // 007a88d0
