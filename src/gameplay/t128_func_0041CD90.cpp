#include "common.h"
struct M64 { f32 m[16]; };
extern "C" void func_001FA490(M64*, const M64*);
extern "C" void func_001F9D70(M64*, void*);
extern "C" void func_001FA090(M64*, f32, f32, f32);
struct Obj {
    char p0[0x1E0]; M64 mat; char p1[0x8420 - 0x220];
    M64 a0[128]; s16 n0, m0; char p2[0xB470 - 0xA424];
    M64 a1[16]; s16 n1, m1; char p3[0xC8C0 - 0xB874];
    M64 a2[16]; s16 n2, m2; char p4[0xDD10 - 0xCCC4];
    M64 a3[16]; s16 n3, m3; char p5[0xE940 - 0xE114];
    M64 a4[8]; s16 n4, m4; char p6[0xF370 - 0xEB44];
    M64 a5[8]; s16 n5, m5; char p7[0xFDA0 - 0xF574];
    M64 a6[8]; s16 n6, m6;
};
#define PUSH(A, N, X) if (o->N < o->X) func_001FA490(&o->A[o->N++], &m); break;
extern "C" void func_0041CD90(Obj* o, u32 k, void* mat, f32 s) {
    M64 m;
    func_001FA490(&m, &o->mat);
    func_001F9D70(&m, mat);
    func_001FA090(&m, s, s, s);
    switch (k) {
    case 0: PUSH(a0, n0, m0)
    case 1: PUSH(a1, n1, m1)
    case 2: PUSH(a2, n2, m2)
    case 3: PUSH(a3, n3, m3)
    case 4: PUSH(a4, n4, m4)
    case 5: PUSH(a5, n5, m5)
    case 6: PUSH(a6, n6, m6)
    }
}
