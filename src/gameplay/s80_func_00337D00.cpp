#include "common.h"
struct Obj { u8 flag; char pad[3]; void* h; };
extern "C" Obj D_00874A00[];
extern "C" char D_008869B0[];
extern "C" Obj* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_00335030(void* a);
extern "C" void func_00335160(void* a);
extern "C" void func_00331FA0(void* a);
extern "C" void func_002C2510(void* a);
extern "C" void func_002C2570(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002C5000(void* a, void* b, int c, int d);
extern "C" void func_00337D00(char* self) {
    func_00335030(self);
    func_00335160(self);
    func_00331FA0(self);
    if (*(int*)(self + 0xD8) >= 3) {
        void* h = *(void**)(self + 0x70);
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_008869B0);
                D_00872C2C = 1;
            }
            D_00873264 = D_00874A00;
        }
        Obj* o = D_00873264;
        if (o && o->flag && o->h) func_002C5000(o->h, h, -1, -1);
        int* p = (int*)(self + 0x80);
        if (*p >= 0) *p = *p + 1;
    }
}
