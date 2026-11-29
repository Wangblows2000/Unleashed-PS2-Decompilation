#include "common.h"
extern "C" s32 func_00119AD0(void);
extern "C" void func_00118F20(void* L);
extern "C" void func_00116C00(void* L, const char* s, s32 n);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void func_00119AE0(void* L, s32 v);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 func_0011AD00(void* L, s32 a, s32 b, s32 c);
extern "C" void func_001199F0(void* L, s32 i, void* out, void* fn);
extern "C" void func_0021FF90(void);
extern "C" char D_007C5B68[];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(int, int);
extern "C" void func_0031AE40(void* L, void** p) {
    s32 top = func_00119AD0();
    s32 ok;
    func_00118F20(L);
    func_00116C00(L, D_007C5B68, -1);
    if (func_0011A5C0(L, -2) < 0) {
        func_00119AE0(L, top);
        ok = 0;
    } else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) {
            func_00119AE0(L, top);
            ok = 0;
        } else {
            func_00119B80(L, -2);
            ok = 1;
        }
    }
    if (ok) {
        void** r = 0;
        func_001199F0(L, -1, &r, (void*)func_0021FF90);
        if (r) { func_000DB420(*(s32*)((char*)r + 4), *(s32*)((char*)p + 4)); }
    }
}
