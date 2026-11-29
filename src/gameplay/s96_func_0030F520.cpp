#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_00118F20(void* L);
extern "C" void func_00116C00(void* L, const char* s, s32 n);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void func_00119AE0(void* L, s32 v);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 func_0011AD00(void* L, s32 a, s32 b, s32 c);
extern "C" void func_001199F0(void* L, s32 i, void* out, void* fn);
extern "C" void func_0011A930(void* L, s32 i, void* out);
extern "C" void func_001F47C0(void* s, s64 v);
extern "C" void func_00119B70(void* L);
extern "C" void func_001F4770(void* d, void* s);
extern "C" void func_001F4700(void* s, s32 f);
extern "C" s32 func_001F46C0(void* s);
extern "C" void func_001FA490(void* a, void* b);
extern "C" void func_003073C0(void);
extern "C" s32 func_0030F520(void* out, void* L, const char* name, void* arg) {
    s32 top = func_00119AD0(L);
    s32 ok;
    func_00118F20(L);
    func_00116C00(L, name, -1);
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
    s32 ok2;
    if (!ok) {
        ok2 = 0;
    } else {
        void* r = 0;
        func_001199F0(L, -1, &r, (void*)func_003073C0);
        if (!r) {
            ok2 = 0;
        } else {
            func_001FA490(*(void**)r, *(void**)arg);
            ok2 = 1;
        }
    }
    if (ok2) {
        s64 v;
        char tmp[16];
        func_0011A930(L, -1, &v);
        func_001F47C0(tmp, v);
        func_00119B70(L);
        func_001F4770(out, tmp);
        func_001F4700(tmp, -1);
        return 0;
    }
    return func_001F46C0(out);
}
