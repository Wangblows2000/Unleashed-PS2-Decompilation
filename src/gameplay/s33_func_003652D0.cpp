#include "common.h"
struct T { char b[16]; };
extern "C" void func_000F98C0(T*, void*);
extern "C" void func_000D2760(T*, s32);
extern "C" u8 func_00365410(void*, T*);
extern "C" u8 func_00365510(void*, T*);
extern "C" s32 func_003652D0(void* self, void* a, void* b) {
    T t1;
    func_000F98C0(&t1, a);
    u8 r1 = func_00365410(self, &t1);
    func_000D2760(&t1, -1);
    if (r1) {
        T t2;
        func_000F98C0(&t2, b);
        u8 r2 = func_00365510(self, &t2);
        func_000D2760(&t2, -1);
        if (r2) return 1;
    }
    return 0;
}
