#include "common.h"
extern "C" s32 func_00119AD0(void);
extern "C" void func_00118F20(void* L);
extern "C" void sq_pushstring(void* L, const char* s, s32 n);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void sq_settop(void* L, s32 v);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 sq_call(void* L, s32 a, s32 b, s32 c);
extern "C" void sq_getinstanceup(void* L, s32 i, void* out, void* fn);
extern "C" void func_0021FF90(void);
extern "C" char D_007C5B68[];
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(int, int);
extern "C" void Sq_PushCVectorInstance(void* L, void** p) {
    s32 top = func_00119AD0();
    s32 ok;
    func_00118F20(L);
    sq_pushstring(L, D_007C5B68, -1);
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
    if (ok) {
        void** r = 0;
        sq_getinstanceup(L, -1, &r, (void*)func_0021FF90);
        if (r) { func_000DB420(*(s32*)((char*)r + 4), *(s32*)((char*)p + 4)); }
    }
}
/* Sq_PushCVectorInstance was func_0031AE40 (address 0x0031AE40); evidence: analysis/naming/names.csv */
