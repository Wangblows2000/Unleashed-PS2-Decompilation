#include "common.h"
struct T { char b[16]; };
struct L { char pad[8]; T t2; T t1; };
extern "C" void func_000F98C0(T*, void*);
extern "C" void func_000D2760(T*, s32);
extern "C" void func_00365E60(void*, T*, s32*);
extern "C" void func_00365FA0(void*, T*, s32*);
extern "C" void func_003651D0(char* self, void* a, void* b) {
    L l;
    s32 v1;
    s32 v2;
    func_000F98C0(&l.t1, a);
    func_00365E60(self, &l.t1, &v1);
    func_000D2760(&l.t1, -1);
    func_000F98C0(&l.t2, b);
    func_00365FA0(self, &l.t2, &v2);
    func_000D2760(&l.t2, -1);
    s32 x2 = v2;
    s32 x1 = v1;
    *(s32*)(self + 0x10000 - 0x5FF0) = x1;
    *(s32*)(self + 0x10000 - 0x5FEC) = x2;
}
