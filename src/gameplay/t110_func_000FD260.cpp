#include "common.h"
struct F { u8 b0; u8 b1; u8 pad[2]; s32 p4; char* p8; u8 bC; u8 padD[0x28 - 0xD]; s32 h28; };
extern "C" char D_007A8E10[];
extern "C" char D_007A8E18[];
extern "C" char D_007A8E20[];
extern s32 D_00872C6C;
extern "C" void func_00681230(char*, const char*, ...);
extern "C" const char* func_000FE410(F*, const char*);
extern "C" void HeapStack_Push(void*);
extern "C" s32 func_000D4DC0(s32, const char*, s32, s32, s32);
extern "C" s32 func_000D4BE0(s32, const char*, void*, s32);
extern "C" void HeapStack_Pop();
extern "C" char* func_000D6BE0(s32);
extern "C" void func_006819D8(char*, const char*);
extern "C" s32 func_000FD260(F* f, const char* name, void* a2, void* a3, s32 sz) {
    char buf[2][0x100];
    u32 i = 0;
    func_00681230(buf[0], D_007A8E10, name);
    char* p = buf[0];
    bool dot = false;
    if (p[0] == '.' && p[1] == '/') {
        p += 2;
        dot = true;
    }
    bool root = false;
    if (*p == '/') {
        p++;
        root = true;
    }
    i ^= 1;
    char* q = buf[i];
    func_00681230(q, D_007A8E10, func_000FE410(f, p));
    if (root) {
        func_00681230(buf[i ^ 1], D_007A8E18, q);
        i ^= 1;
    }
    if (dot) {
        func_00681230(buf[i ^ 1], D_007A8E20, buf[i]);
        i ^= 1;
    }
    char* path = buf[i];
    if (sz) {
        f->p4 = sz;
        f->b0 = 3;
    }
    HeapStack_Push(a2);
    if (sz) f->h28 = func_000D4DC0(D_00872C6C, path, sz, 0, 1);
    else f->h28 = func_000D4BE0(D_00872C6C, path, a3, 1);
    HeapStack_Pop();
    if (f->p8 == 0) {
        f->p8 = func_000D6BE0(0x80);
        f->bC = 1;
    }
    func_006819D8(f->p8, name);
    f->b1 = 1;
    return 1;
}
