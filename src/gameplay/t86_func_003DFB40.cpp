#include "common.h"
struct Inst3DFB40 { char pad[0x28]; s32 w28; };
struct S3DFB40 { char pad[0x14]; u16 h14; char pad16[0xBF0 - 0x16]; s32 wBF0; };
extern "C" Inst3DFB40* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_008914C0[];
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, int);
extern "C" void func_00539F80(void*, void (*)(void*, int), void*);
extern "C" void func_003B39B0(S3DFB40*);
extern "C" s32 func_003B00A0(S3DFB40*);
extern "C" void func_003B0370(S3DFB40*);
extern "C" void func_003E8900(S3DFB40*);
extern "C" void func_0046EDC0(S3DFB40*);
static inline Inst3DFB40* inst() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_008914C0);
            D_00872C04 = 1;
        }
        D_00872C08 = (Inst3DFB40*)D_00874500;
    }
    return D_00872C08;
}
static inline bool is6() { return inst()->w28 == 6; }
extern "C" void func_003DFB40(S3DFB40* s) {
    s32 ok = is6();
    if (ok) {
        func_003B39B0(s);
        if (s->wBF0 == 0) {
            s32 b = 1;
            if (s->h14 == 0x53F) goto test;
            if (s->h14 != 0) {
                s->h14 = 0;
            } else {
                do {
                    b = 0;
                    s->h14 = 0x53F;
                test:;
                } while ((s8)b);
            }
        }
        if (func_003B00A0(s)) {
            func_003B0370(s);
        } else {
            if (s->wBF0 == 2) func_003E8900(s);
            if (s->wBF0 == 3) func_0046EDC0(s);
        }
    }
}
