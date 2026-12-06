#include "common.h"
struct Loc { u8 flags; char pad[3]; void* p; void* q; };
struct T { int f0; int f4; char* f8; };
extern "C" int func_00681AF0(void*);
extern "C" void* Heap_Alloc(int, int, int, int);
extern "C" void func_006819D8(void*, void*);
extern "C" void func_000D6700(void*);
extern "C" void func_0067EBC0(void*, void*, int);
extern "C" void Vec3Vector_InsertFill(T*, void*, int, Loc*);
extern "C" int func_000DC0C0(T* t, void* name, void* data, int n) {
    Loc loc = {0, {0, 0, 0}, 0, 0};
    loc.p = Heap_Alloc(func_00681AF0(name) + 1, 0, 0, 0);
    if (!loc.p) return -1;
    func_006819D8(loc.p, name);
    if (n) {
        loc.q = Heap_Alloc(n, 0, 0, 0);
        if (!loc.q) {
            func_000D6700(loc.p);
            return -1;
        }
        loc.flags |= 1;
        func_0067EBC0(loc.q, data, n);
    } else {
        loc.q = data;
    }
    Vec3Vector_InsertFill(t, t->f8 + t->f4 * 12, 1, &loc);
    return t->f4 - 1;
}
