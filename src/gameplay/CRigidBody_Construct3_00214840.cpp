#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern "C" void* D_00872F58;
class RC { public: virtual ~RC(); u16 h4; s16 h6; };
struct R { char p0[4]; u16 h4; s16 h6; };
class CC_hkMemoryStreamReader : public RC { public:
    char raw[0x1C - 8];
    CC_hkMemoryStreamReader(s32 a, s32 b, int c);
    static void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x19); ((u16*)p)[2] = n; return p; }
};
struct T2 { char p0[0xC]; void*** xC; };
class CC_hkBinaryPackfileReader { public:
    virtual ~CC_hkBinaryPackfileReader(); virtual void v1(); virtual void v2(); virtual void v3(CC_hkMemoryStreamReader*); virtual void v4();
    virtual void* v5(void*); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual R* v11();
    u16 h4; s16 h6; char raw[0x88 - 8];
    CC_hkBinaryPackfileReader();
    static void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 6); ((u16*)p)[2] = n; return p; }
};
class UnkVirt_00214840 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int, int, char*, char*, int); };
struct Buf { void* vt; char p4[0xC]; };
extern "C" {
extern u8 D_00850280[];
extern u8 D_0084F1E0[];
extern void* D_00872F60;
extern UnkVirt_00214840* D_00872F5C;
extern char D_007C51E0[];
extern char D_007C5210[];
extern char D_0082B1E0[];
extern char D_00828E40[];
void CEntityUnit_Construct(void*, s32);
int func_00657D30(CC_hkBinaryPackfileReader*, void*);
void hkErrStream_Construct2(Buf*, char*, int);
void func_00555C20(Buf*, char*);
void hkBaseObject_Construct36(Buf*, int);
void* func_00553B80(char*);
T2* func_00654FF0(void*, void*, int);
void func_00214CB0(void*, void*);
void func_005F4340(void*);
}
template <class X> static inline void Release(X* o) {
    if (o->h4) {
        if (--o->h6 == 0) delete o;
    }
}
extern "C" char* CRigidBody_Construct3(char* s, s32 a1, s32 a2, s32 a3) {
    CEntityUnit_Construct(s, a1);
    *(void**)s = D_00850280;
    *(s32*)(s + 0xB0) = 0;
    *(s32*)(s + 0xB4) = 0;
    *(s32*)(s + 0xB8) = 0;
    *(s32*)(s + 0xBC) = 0;
    *(s32*)(s + 0xC0) = 0;
    *(s32*)(s + 0xC4) = 0;
    *(s32*)(s + 0xC8) = 0;
    CC_hkBinaryPackfileReader* a = new CC_hkBinaryPackfileReader;
    CC_hkMemoryStreamReader* b = new CC_hkMemoryStreamReader(a2, a3, 2);
    a->v3(b);
    if (func_00657D30(a, D_00872F60)) {
        Buf t;
        char str[0x200];
        hkErrStream_Construct2(&t, str, 0x200);
        func_00555C20(&t, D_007C51E0);
        D_00872F5C->v3(1, 0, str, D_007C5210, 0x40);
        t.vt = D_0084F1E0;
        hkBaseObject_Construct36(&t, 0);
    }
    R* r = a->v11();
    *(R**)(s + 0xC8) = r;
    if (r->h4) r->h6++;
    T2* t2 = func_00654FF0(a->v5(func_00553B80(D_0082B1E0)), func_00553B80(D_00828E40), 0);
    Release(b);
    Release(a);
    char* c = *(char**)((char*)t2 + 0xC);
    c = *(char**)c;
    c = *(char**)(c + 8);
    void* x = *(void**)c;
    func_00214CB0(s, x);
    func_005F4340(x);
    return s;
}
/* CRigidBody_Construct3 was func_00214840 (address 0x00214840); evidence: analysis/naming/names.csv */
