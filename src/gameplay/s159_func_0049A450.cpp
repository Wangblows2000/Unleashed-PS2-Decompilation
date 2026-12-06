#include "common.h"
class UnkVirt_0049A450 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); };
extern char D_007C2DE0[];
extern char D_00766B30[];
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00491060();
extern "C" void func_00497BB0();
extern "C" void func_00492850();
extern "C" void func_001BFD30(void*, void*, void*, void*);
extern "C" UnkVirt_0049A450* func_000D6BD0(int);
extern "C" UnkVirt_0049A450* CSonicAnimation_Construct(UnkVirt_0049A450*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_0049A8A0(void*, void*, void*, void*, int, void*, void*);
extern "C" void func_0015EEA0(void*, int, int);
extern "C" void func_00160980(void*, void*, void*);
extern "C" void func_0015F480(void*, int);
extern "C" void func_0015F6E0(void*, int);
extern "C" void* func_001C57E0(void*);
extern "C" void func_001DB1B0(void*);
extern "C" void func_0049A450(char* self, void* a1, void* a2, void* a3) {
    HeapStack_Push(0xB);
    for (unsigned i = 0; i < 4; i++) func_001FA490(self + 0x550 + i * 0x40, D_007C2DE0);
    func_00491060();
    func_00497BB0();
    func_00492850();
    func_001BFD30(self, a1, a2, a3);
    if (!*(void**)(self + 0x650)) {
        UnkVirt_0049A450* q = func_000D6BD0(0x270);
        if (q) q = CSonicAnimation_Construct(q);
        *(UnkVirt_0049A450**)(self + 0x650) = q;
        q->v21();
    }
    void* t0 = func_000FDA10(func_000FDA10(func_000FDA10(a2, 0), 2), 0);
    void* t1 = func_000FDA10(func_000FDA10(a2, 2), 2);
    void* t2 = func_000FDA10(func_000FDA10(a2, 1), 2);
    void* t3 = func_000FDA10(func_000FDA10(a2, 3), 2);
    func_0049A8A0(self, *(void**)(self + 0x650), t0, t1, 0, t2, t3);
    func_0015EEA0(*(void**)(self + 0x650), 0, 1);
    void* u = func_000FDA10(func_000FDA10(a2, 1), 0);
    func_00160980(*(char**)(self + 0x114) + 0x150, u, D_00766B30);
    func_0015F480(*(void**)(self + 0x114), 0xD5);
    func_0015F6E0(*(void**)(self + 0x114), 0xD5);
    HeapStack_Pop();
    func_001DB1B0(func_001C57E0(self));
}
