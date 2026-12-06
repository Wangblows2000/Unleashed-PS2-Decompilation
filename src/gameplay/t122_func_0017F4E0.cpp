#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
class X { public: char pad[0xC]; virtual ~X(); };
template <class T> struct UnkScopedPtr {
    T* px;
    UnkScopedPtr(T* p) : px(p) {}
    ~UnkScopedPtr() { delete px; }
    void swap(UnkScopedPtr& b) { T* tmp = b.px; b.px = px; px = tmp; }
    void reset(T* p) { UnkScopedPtr<T>(p).swap(*this); }
};
class UnkVirt_0017F4E0 {
public:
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
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50(s32 a);
};
class O : public UnkVirt_0017F4E0 {
public:
    char p0[0x114 - 4]; void* m114; char p1[0x120 - 0x118]; char m120[4];
    char p2[0x37C - 0x124]; UnkScopedPtr<X> m37C; char p3[0x3E0 - 0x380]; s32 m3E0; f32 m3E4; s32 m3E8;
    char p4[0x3FC - 0x3EC]; char m3FC[0x14]; char m410[0x68]; char m478[8]; char m480[0xB0]; s32 m530;
};
struct CO_0017F940_0017E370 { char pad[8]; CO_0017F940_0017E370(void* p); ~CO_0017F940_0017E370(); };
struct CO_0017F7A0_0017E2C0 { char pad[8]; CO_0017F7A0_0017E2C0(void* p); ~CO_0017F7A0_0017E2C0(); };
extern "C" {
extern f32 D_00872E4C;
extern void* D_00872F48;
extern void* D_00872F58;
extern char D_007C2DD0[], D_007C2DC0[];
void CPlayerContext_vfunc01(O* o, s32 a, s32 b, void* c);
void func_001785D0(void* p);
void func_002D5A90(void* p, O* o);
void func_002F1820(void* p, O* o);
X* CBitSet_unsigned_int_Construct(void* p, s32 a);
void func_001856D0(O* o, s32 a);
void* func_000FDA10(void* p, s32 a);
void* func_001ECFA0(void* p);
void* func_00201E80(void* p, void* q);
void func_0017F910(const CO_0017F940_0017E370& t, void* m);
void func_0017F770(const CO_0017F7A0_0017E2C0& t, void* m);
s32 func_00167510(void* a, void** p, f32* f, s32 id);
f32 func_00167660(void* p);
char* func_00552A30(void* pool, s32 a, s32 b);
char* hkpSphereShape_Construct(char* p, f32 f);
void* func_001FE690(void* p);
void* Bitset128_ConstructWithBit(void* p, s32 a);
void* func_001FEE70(void* a, void* b);
void* func_00201EC0(void* p, void* a, void* b, void* c, void* d, void* e);
void func_001906F0(O* o);
void func_00188D10(O* o);
}
inline f32 K(O* o, s32 id) {
    void* p; f32 k;
    if (func_00167510(o->m114, &p, &k, id)) return k * func_00167660(p);
    return D_00872E4C;
}
extern "C" void func_0017F4E0(O* self, s32 a1, s32 a2, void* a3) {
    CPlayerContext_vfunc01(self, a1, a2, a3);
    self->v16();
    func_001785D0(self->m120);
    func_002D5A90(self->m3FC, self);
    func_002F1820(self->m410, self);
    {
        X* p = (X*)func_000D6BD0(0x10);
        if (p) p = CBitSet_unsigned_int_Construct(p, self->m530);
        self->m37C.reset(p);
    }
    func_001856D0(self, 0);
    self->v49();
    self->v50(*(s32*)((char*)func_000FDA10(a3, 0) + 0x14));
    self->v5();
    {
        void* q = func_000D6BD0(4);
        if (q) q = func_00201E80(q, func_001ECFA0(D_00872F48));
        func_0017F910(CO_0017F940_0017E370(q), self->m478);
    }
    f32 f;
    f = K(self, 0x11);
    {
        char* w;
        void* r = func_000D6BD0(8);
        if (r) {
            w = func_00552A30(D_00872F58, 0x20, 0x26);
            *(s16*)(w + 4) = 0x20;
            if (w) w = hkpSphereShape_Construct(w, f);
            void* g = func_001ECFA0(D_00872F48);
            char b[0x18];
            char a[0x10];
            void* x = func_001FE690(a);
            r = func_00201EC0(r, g, w, D_007C2DD0, D_007C2DC0, func_001FEE70(x, Bitset128_ConstructWithBit(b, 0x15)));
        }
        func_0017F770(CO_0017F7A0_0017E2C0(r), self->m480);
    }
    f32 v = K(self, 0x59);
    self->m3E0 = 0;
    self->m3E4 = v;
    self->m3E8 = 0;
    func_001906F0(self);
    func_00188D10(self);
}
