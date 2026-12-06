#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void func_00118F30(void* a);
extern "C" void sq_pushstring(void* a, void* b, s32 c);
extern "C" s32 func_0011A500(void* a, s32 b);
extern "C" void func_00119B80(void* a, s32 b);
extern "C" void func_00119030(void* a, s32 b);
extern "C" void func_00116CB0(void* a, s32 b);
extern "C" s32 sq_call(void* a, s32 b, s32 c, s32 d);
extern "C" s32 sq_getinstanceup(void* a, s32 b, void* c, u32 d);
extern "C" void sq_settop(void* a, s32 b);
extern "C" char D_007ACA10[];
extern "C" s32 sqstd_createblob(void* a, s32 arg) {
    s32 s0 = func_00119AD0(a);
    func_00118F30(a);
    sq_pushstring(a, D_007ACA10, -1);
    if (func_0011A500(a, -2) >= 0) {
        func_00119B80(a, -2);
        func_00119030(a, 1);
        func_00116CB0(a, arg);
        u8* loc = 0;
        if (sq_call(a, 2, 1, 0) >= 0) {
            if (sq_getinstanceup(a, -1, &loc, 0x80000002) >= 0) {
                func_00119B80(a, -2);
                return *(s32*)(loc + 0x10);
            }
        }
    }
    sq_settop(a, s0);
    return 0;
}
/* sqstd_createblob was func_00158720 (address 0x00158720); evidence: analysis/naming/names.csv */
