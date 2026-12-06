#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" void func_00286C50(void*);
extern "C" u8 D_0084A130[];
class C_00851F40 {
public:
    virtual void v0();
    virtual void v1(void*);
    char m[8];
    s32 xC;
    C_00851F40() {
        char* p = m;
        CSDLIB_RCPtrAbs_Construct(p);
        *(void**)p = D_0084A130;
        func_002865A0(p, 0);
        func_00286560(p, 0);
        xC = 0;
    }
};
class C_00851F30 : public C_00851F40 {
public:
    C_00851F30(void* a) { v1(a); }
    virtual void v1(void*);
};
struct S { char pad[0x88]; C_00851F30* x88; char pad2[0xD0 - 0x8C]; f32 xD0; char pad3[0xE4 - 0xD4]; s32 xE4; char pad4[0xF0 - 0xE8]; s32 xF0; char* xF4; };
extern "C" void func_00288050(S* s, s32 a, s32 b, void* c, f32 f) {
    func_00286C50(s);
    s->xF0 = a;
    s->xE4 = b;
    s->xD0 = f;
    if (c) {
        s->x88 = new (s->xF4) C_00851F30(c);
    }
}
