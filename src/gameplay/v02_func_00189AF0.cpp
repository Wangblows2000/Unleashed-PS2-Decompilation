#include "common.h"
extern "C" u8 D_0084A2C0[];
struct CVector {
    f32 x, y, z;
    void* vt;
    CVector(const CVector&);
    ~CVector() { vt = D_0084A2C0; }
};
class UnkSPB_00189AF0 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkSPB_00189AF0* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    char* px;
    SC pn;
};
extern "C" void func_000DCC90(void* t, s32 a);
extern "C" void func_000D2760(void* t, int f);
class CO_000DCC90_000D2760 {
    char pad[0xC];
public:
    CO_000DCC90_000D2760(s32 a) { func_000DCC90(this, a); }
    ~CO_000DCC90_000D2760() { func_000D2760(this, -1); }
};
extern "C" s32 D_00870BAC;
extern "C" const char D_007B1930[];
extern "C" void func_00189FD0(void* o, int f);
extern "C" SP Message_MsgGetReactionPlateInfo_MakeSharedPtr();
extern "C" void func_0016E8B0(void* o, const char* s, int n, void* a, SP p);
extern "C" CVector func_00189010(void* o);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" SP func_0016EA40(void* o, const CO_000DCC90_000D2760& x);
extern "C" SP func_00192890(SP p);
extern "C" void func_00694740(char* a, char* b, s32 c, s32 d, void* e, f32 f, f32 g);
extern "C" void func_0016E770(void* o, SP p);
extern "C" void func_00189AF0(char* o, void* a, void* b) {
    if (!a || !b) {
        func_00189FD0(o, 0);
        return;
    }
    SP s = Message_MsgGetReactionPlateInfo_MakeSharedPtr();
    func_0016E8B0(o, D_007B1930, 0x111A, a, s);
    if (b) {
        func_000DB420(o + 0x290, func_0016FF70(func_00189010(o)));
        SP r = func_00192890(func_0016EA40(o, CO_000DCC90_000D2760(D_00870BAC)));
        char* p = s.px;
        func_00694740(r.px, p + 0x20, *(s32*)(p + 0x10), *(s32*)(p + 0x38), b, *(f32*)(p + 0x30), *(f32*)(p + 0x34));
        func_0016E770(o, r);
    }
}
