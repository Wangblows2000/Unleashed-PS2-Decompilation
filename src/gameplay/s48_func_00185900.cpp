#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00178630(void*, s32);
extern "C" s32 func_0018FD90(void*);
extern "C" s32 func_001788D0(void*, s32);
extern "C" void func_000DCC90(V*, void*);
extern "C" void func_0016E760(void*, V*);
extern "C" void func_000D2760(V*, s32);
extern void* D_00870B98;
struct S { char pad[0x120]; char sub[0x25C]; void* m; };
extern "C" s32 func_00185900(S* self) {
    if (func_00178630(self->sub, 0x10) != 0) return 0;
    if (func_0018FD90(self) != 0) return 0;
    if (func_001788D0(self->m, 0x30) != 0) return 0;
    if (func_00178630(self->sub, 0) != 0) {
        V a;
        func_000DCC90(&a, D_00870B98);
        func_0016E760(self, &a);
        func_000D2760(&a, -1);
        return 1;
    }
    return 0;
}
