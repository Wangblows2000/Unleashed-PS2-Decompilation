#include "common.h"
extern "C" char D_007F0C40[];
extern "C" char D_007F0C50[];
extern f32 D_00871C60;
extern f32 D_00871BD8;
extern f32 D_00871BDC;
extern f32 D_00871BE0;
extern f32 D_00871BE4;
extern "C" void* func_00364F90();
extern "C" int func_0036D030(void* a);
extern "C" void func_00681230(void* d, void* f, int n);
extern "C" void func_00345A40(void* a, void* b);
extern "C" void func_000DCC90(void* a, void* b);
extern "C" void func_000D2760(void* a, int n);
extern "C" void func_003493E0(void* o, void* a, void* b, f32 x, f32 y);
extern "C" void func_00348F60(void* o, void* a, void* b, f32 x);
extern "C" void func_00348CD0(void* o, void* a, void* b, f32 x);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void* a);
struct Str { unsigned f; char pad[4]; char* p; int q; };
struct Buf { char b[0x20]; };
extern "C" void func_003ADFA0(char* self) {
    Str a1, b1, a2, b2, a3, b3, a4, b4, a5, b5;
    Buf buf;
    func_00681230(&buf, D_007F0C40, func_0036D030(func_00364F90()) + 1);
    func_00345A40(*(void**)(self + 0x588), self + 0x58C);
    f32 f = 448.0f * D_00871C60;
    func_000DCC90(&a1, D_007F0C50);
    func_000DCC90(&b1, &buf);
    func_003493E0(*(void**)(self + 0x588), &a1, &b1, 512.0f, f);
    func_000D2760(&b1, -1); func_000D2760(&a1, -1);
    if (func_0047DAA0(func_0047D8A0()) == 0) {
        func_000DCC90(&a2, D_007F0C50); func_000DCC90(&b2, &buf);
        func_00348F60(*(void**)(self + 0x588), &a2, &b2, D_00871BD8);
        func_000D2760(&b2, -1); func_000D2760(&a2, -1);
        func_000DCC90(&a3, D_007F0C50); func_000DCC90(&b3, &buf);
        func_00348CD0(*(void**)(self + 0x588), &a3, &b3, D_00871BDC);
        func_000D2760(&b3, -1); func_000D2760(&a3, -1);
    } else {
        func_000DCC90(&a4, D_007F0C50); func_000DCC90(&b4, &buf);
        func_00348F60(*(void**)(self + 0x588), &a4, &b4, D_00871BE0);
        func_000D2760(&b4, -1); func_000D2760(&a4, -1);
        func_000DCC90(&a5, D_007F0C50); func_000DCC90(&b5, &buf);
        func_00348CD0(*(void**)(self + 0x588), &a5, &b5, D_00871BE4);
        func_000D2760(&b5, -1); func_000D2760(&a5, -1);
    }
}
