#include "common.h"
extern "C" {
void func_0067ECC8(void*, int, int);
void func_006AA810(void*);
void func_006AA910(int);
void func_006A6978(int, int);
int func_00502660(int);
void func_006A3FB0();
void* func_000D6550(int, int, int, int);
void func_006A03A8(int, const char*, int, void*);
int func_006A0D90(int);
void func_006A62F8();
void func_006B0910();
void func_006A59A8(int, int);
void func_00504B30();
void func_00504B70();
extern const char D_00815C80[];
extern const char D_00815C90[];
struct L116 { const char* p; int a, b, c, d; };
struct S116M { char pad0[4]; void* w4; char pad[0x190 - 8]; u8 b190; };
int func_00504D20(S116M* s) {
    if (s->b190) return 1;
    L116 l;
    func_0067ECC8(&l, 0, 0x14);
    l.p = D_00815C80;
    l.c = 0;
    l.d = 0;
    func_006AA810(&l);
    func_006AA910(0);
    func_006A6978(0, 0);
    func_00502660((int)func_00504B30);
    func_006A3FB0();
    s->w4 = func_000D6550(0x4BDC, 0, 0, 0);
    func_006A03A8(0, D_00815C90, 0, s->w4);
    for (;;) {
        if (func_006A0D90(0) == 3) break;
        func_006A62F8();
    }
    func_006B0910();
    func_006A59A8((int)func_00504B70, 0);
    s->b190 = 1;
    return 1;
}
}
