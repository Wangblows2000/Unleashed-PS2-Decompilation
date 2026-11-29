#include "common.h"
struct IVec;
extern "C" void func_000D71D0(IVec* v, u32* pos, u32 n, const u32* val);
struct IVec { u32 cap; u32 size; u32* data;
    void push_back(const u32& x) { func_000D71D0(this, data + size, 1, &x); } };
struct E { f32 a; IVec v; };
struct OVec {
    u32 cap;
    u32 size;
    E* data;
    OVec() : cap(0), size(0), data(0) {}
};
struct Src {
    char pad0[0x14];
    u32 n;
    E* data;
    char pad1C[4];
    char f20[0x10];
    char f30[0x10];
    char f40[0x10];
    char f50[0x10];
    f32 f60;
};
class UnkVirt_0017AE90 { public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36(s32 k);
};
extern "C" void func_0017D0B0(OVec* v, u32 n);
extern "C" void func_0017D1C0(OVec* v, s32 f);
extern "C" UnkVirt_0017AE90* func_0016C030(void* self);
extern "C" void func_0018A250(UnkVirt_0017AE90* o, OVec* v, void* a, void* b, void* c, void* d, f32 f);
extern "C" s32 func_00680488();
extern "C" void func_0017AE90(void* self, Src* p) {
    u32 n = p->n;
    OVec v;
    func_0017D0B0(&v, n);
    for (u32 i = 0; i < n; i++) {
        v.data[i].a = p->data[i].a;
        for (u32 j = 0; j < p->data[i].v.size; j++) {
            v.data[i].v.push_back(p->data[i].v.data[j]);
        }
    }
    func_0018A250(func_0016C030(self), &v, p->f20, p->f30, p->f40, p->f50, p->f60);
    s32 k = 0x2B;
    k += func_00680488() % 2;
    func_0016C030(self)->v36(k);
    func_0017D1C0(&v, 0);
}
