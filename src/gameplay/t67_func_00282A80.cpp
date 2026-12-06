#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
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
class UnkVirt_00282A80 { public: virtual ~UnkVirt_00282A80(); };
struct S { char pad[0x38]; UnkVirt_00282A80* x38; char pad2[0x64 - 0x3C]; char* x64; };
extern "C" void func_00282A80(S* s, void* a) {
    if (s->x38) {
        s->x38->~UnkVirt_00282A80();
        s->x38 = 0;
    }
    if (a) {
        s->x38 = (UnkVirt_00282A80*)new (s->x64 + 0x20) C_00851F30(a);
    }
}
