#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" void CsdmScene_ResetState(void*);
extern "C" u8 D_0084A130[];
class CSDLIB_CResourceBase_CSDLIB_FontList {
public:
    virtual void v0();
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
struct S { char pad[0x88]; CSDLIB_CFontList* x88; char pad2[0xD0 - 0x8C]; f32 xD0; char pad3[0xE4 - 0xD4]; s32 xE4; char pad4[0xF0 - 0xE8]; s32 xF0; char* xF4; };
extern "C" void CsdmScene_InitWithFontList(S* s, s32 a, s32 b, void* c, f32 f) {
    CsdmScene_ResetState(s);
    s->xF0 = a;
    s->xE4 = b;
    s->xD0 = f;
    if (c) {
        s->x88 = new (s->xF4) CSDLIB_CFontList(c);
    }
}
/* CsdmScene_InitWithFontList was func_00288050 (address 0x00288050); evidence: analysis/naming/names.csv */
