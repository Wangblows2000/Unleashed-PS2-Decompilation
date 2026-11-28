#include "common.h"
extern "C" s32 func_00100740(void* p, const void* s);
extern "C" s32 func_00681230(char* buf, const void* fmt, const void* a, const void* b);
extern "C" void func_006819D8(char* buf, const void* s);
extern "C" u8 D_007CB8A8[];
extern "C" u8 D_007CB8B0[];
class UnkVirt_0028F260 { public: virtual void v0(char* s); u32 flags; char rest[0x20]; };
extern "C" void func_0028F260(UnkVirt_0028F260* t, const void* msg) {
    char buf[0x200];
    if (func_00100740(&t->flags, D_007CB8A8)) {
        const void* n = (t->flags & 1) ? *(void**)&t->rest[4] : (const void*)((char*)t + 5);
        func_00681230(buf, D_007CB8B0, n, msg);
    } else {
        func_006819D8(buf, msg);
    }
    t->v0(buf);
}
