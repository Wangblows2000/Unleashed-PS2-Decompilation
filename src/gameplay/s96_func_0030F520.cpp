#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_00118F20(void* L);
extern "C" void sq_pushstring(void* L, const char* s, s32 n);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void sq_settop(void* L, s32 v);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 sq_call(void* L, s32 a, s32 b, s32 c);
extern "C" void sq_getinstanceup(void* L, s32 i, void* out, void* fn);
extern "C" void func_0011A930(void* L, s32 i, void* out);
extern "C" void SquirrelObject_ConstructFromHandle(void* s, s64 v);
extern "C" void func_00119B70(void* L);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" void SquirrelObject_Destruct(void* s, s32 f);
extern "C" s32 SquirrelObject_Construct(void* s);
extern "C" void func_001FA490(void* a, void* b);
extern "C" void func_003073C0(void);
extern "C" s32 func_0030F520(void* out, void* L, const char* name, void* arg) {
    s32 top = func_00119AD0(L);
    s32 ok;
    func_00118F20(L);
    sq_pushstring(L, name, -1);
    if (func_0011A5C0(L, -2) < 0) {
        sq_settop(L, top);
        ok = 0;
    } else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (sq_call(L, 1, 1, 1) < 0) {
            sq_settop(L, top);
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
        sq_getinstanceup(L, -1, &r, (void*)func_003073C0);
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
        SquirrelObject_ConstructFromHandle(tmp, v);
        func_00119B70(L);
        SquirrelObject_CopyConstruct(out, tmp);
        SquirrelObject_Destruct(tmp, -1);
        return 0;
    }
    return SquirrelObject_Construct(out);
}
