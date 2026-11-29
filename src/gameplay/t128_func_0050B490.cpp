#include "common.h"
struct Sng { char pad[0x28]; int mode; int is(int m) { return mode == m; } };
extern Sng* D_00872C08;
extern s8 D_00872C04;
extern Sng D_00874500;
extern char D_0089C090[];
extern "C" char D_008165A0[];
extern "C" void func_000D0230(Sng*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(Sng*, void (*)(), char*);
extern "C" u8 func_005104D0(char*);
extern "C" int func_002173B0(char*, char*);
extern "C" void func_00216E70(char*);
extern "C" int func_00364F90();
extern "C" void func_00365370(int, int);
extern "C" void func_00365470(int, int);
extern "C" int func_003653E0(int);
extern "C" void func_003432D0(int);
extern "C" void func_00514A70(char*);
extern "C" void func_000FD190(char*);
extern "C" void func_00222FD0(int);
extern "C" void func_000D6900(int);
static inline Sng* get() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, D_0089C090);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_0050B490(char* s) {
    if (func_005104D0(s) == 1) return;
    if (!func_002173B0(s + 0x3EC, D_008165A0)) return;
    if (get()->is(0x11) || get()->is(0x12) || get()->is(0x13) || get()->is(0x14)) {
        func_00216E70(s + 0x570);
        *(int*)(s + 0xBF0) = 0;
        func_00365370(func_00364F90(), 5);
        int v;
        if (*(u8*)(s + 0x94) == 0x19) v = 3;
        else v = 1;
        func_00365470(func_00364F90(), v);
        func_003432D0(*(int*)(s + 0x588));
    }
    func_00514A70(s);
    func_00216E70(s + 0x430);
    func_00216E70(s + 0x3EC);
    func_00216E70(s + 0x724);
    func_00216E70(s + 0x6B0);
    func_003432D0(*(int*)(s + 0x73C));
    func_003432D0(*(int*)(s + 0x6C8));
    func_000FD190(s + 0x684);
    func_000FD190(s + 0x6F8);
    *(u8*)(s + 0x192) = 0;
    *(u8*)(s + 0x102) = 0;
    *(u8*)(s + 0x191) = 0;
    *(u8*)(s + 0x101) = 1;
    *(u8*)(s + 0x94) = 0;
    if (func_003653E0(func_00364F90()) == 3) func_00222FD0(*(int*)(s + 0xC));
    func_000D6900(6);
}
