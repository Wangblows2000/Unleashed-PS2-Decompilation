#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" void* func_002864C0(void*);
extern "C" void func_00282A80(void*, void*);
extern "C" void func_000FEA60(void** p);
extern "C" void func_0028E190(s32, s32, s32);
extern "C" u8 D_0084A130[];
class CSDLIB_CResourceBase_CSDLIB_FontList {
public:
    virtual ~CSDLIB_CResourceBase_CSDLIB_FontList();
    virtual void v1(void*);
    char m[8];
    s32 xC;
    CSDLIB_CResourceBase_CSDLIB_FontList() {
        char* p = m;
        CSDLIB_RCPtrAbs_Construct(p);
        *(void**)p = D_0084A130;
        func_002865A0(p, 0);
        func_00286560(p, 0);
        xC = 0;
    }
};
class CSDLIB_CFontList : public CSDLIB_CResourceBase_CSDLIB_FontList {
public:
    CSDLIB_CFontList(void* a) { v1(a); }
    virtual void v1(void*);
};
struct P8C { char pad[0xC]; s32 xC; };
struct S {
    char pad0[0xC];
    s32 xC;
    char pad10[0x88 - 0x10];
    CSDLIB_CResourceBase_CSDLIB_FontList* x88;
    P8C* x8C;
    char pad90[0xD8 - 0x90];
    char xD8[8];
    void* xE0;
    char padE4[0xF4 - 0xE4];
    char* xF4;
};
extern "C" void func_002882D0(S* s, void* a) {
    if (s->x88) {
        s->x88->~CSDLIB_CResourceBase_CSDLIB_FontList();
        s->x88 = 0;
    }
    void* local = s->xE0;
    while (local != (void*)s->xD8) {
        func_00282A80(func_002864C0((char*)local + 0x14), a);
        func_000FEA60(&local);
    }
    if (a) {
        s->x88 = new (s->xF4) CSDLIB_CFontList(a);
        func_0028E190(s->x8C->xC, s->xC, s->x88->xC);
    }
}
