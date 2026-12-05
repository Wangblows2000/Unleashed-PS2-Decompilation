#include "common.h"
struct Mgr { char pad[0x28]; s32 m28; };
struct H { char pad[4]; u16 h4; };
extern "C" {
s8 func_003B3DF0();
s32 func_001ECBB0(s32 a);
f32 func_001ECBA0(s32 a);
s32 func_001ED7D0(s32 a, s32 b, s32 c);
s32 func_00324B20(s32 a);
void func_00218440(void* p, f32 f);
void func_000D0230(void* p);
void func_000D02D0(void* p, s32 f);
void func_00539F80(void* p, void (*d)(void*, s32), void* n);
void func_003A82E0(void* s, f32 f);
void func_00445270(void* s, f32 f);
s32 func_003ADD20(void* s);
void func_003B3290(void* s, f32 f);
extern s32 D_00872F48;
extern u8 D_00871C2C;
extern Mgr* D_00872C08;
extern s8 D_00872C04;
extern char D_00874500[];
extern char D_00890FB0[];
}
static inline Mgr* Inst() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = (Mgr*)D_00874500;
    }
    return D_00872C08;
}
static inline s32 Is(s32 m) { s32 b = Inst()->m28 == m; return b; }
extern "C" void func_003A8590(char* s, f32 dt) {
    if (func_003B3DF0() < 2) {
        if (func_001ECBB0(D_00872F48)) dt = func_001ECBA0(D_00872F48);
        if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
            if (!func_00324B20(2) || D_00871C2C) func_00218440(s + 0x1C4, dt);
        } else {
            if (!func_00324B20(2)) func_00218440(s + 0x1C4, dt);
        }
        func_00218440(s + 0x2C0, dt);
        if (Is(9)) {
            func_00218440(s + 0x628, dt);
            func_00218440(s + 0x5E4, dt);
        }
        func_00218440(s + 0x208, dt);
        func_00218440(s + 0x6B0, dt);
        func_00218440(s + 0x724, dt);
        if (Is(0x11) || Is(0x12) || Is(0x13) || Is(0x14)) {
            func_00218440(s + 0x3A8, dt);
            func_00218440(s + 0x430, dt);
            func_00218440(s + 0x3EC, dt);
        }
        if (Is(6)) {
            func_00218440(s + 0x4FC, dt);
            func_00218440(s + 0x24C, dt);
            func_00218440(s + 0x3EC, dt);
            func_00218440(s + 0x3A8, dt);
            func_00218440(s + 0x474, dt);
            func_00218440(s + 0x4B8, dt);
            func_00218440(s + 0x430, dt);
        }
        if (!func_00324B20(2)) func_00218440(*(void**)(s + 0x878), dt);
        if (Is(4)) {
            func_003A82E0(s, dt);
            func_00218440(s + 0x7DC, dt);
            func_00218440(s + 0x83C, dt);
            func_00218440(s + 0x7F4, dt);
            func_00445270(s, dt);
            func_00218440(s + 0x66C, dt);
            func_00218440(s + 0x3A8, dt);
            if (func_003ADD20(s)) func_003B3290(s, dt);
        }
        func_00218440(s + 0x570, dt);
    } else {
        (*(H**)s)->h4 |= 4;
    }
}
