#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
struct M64 { f32 m[16]; };
extern "C" char D_007F4440[];
extern "C" SP Message_MsgGetPosition_MakeSharedPtr(CVector*);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, int, SP);
extern "C" M64 func_001F9E20(void*);
extern "C" CVector func_001DA790(const M64&, const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" void func_001FA0A0(M64*);
extern "C" void func_001FA0B0(M64*, void*);
extern "C" void func_001F9E80(M64*, void*);
extern "C" void func_001FA490(void*, M64*);
extern "C" int func_003DB690(char* self, char* o) {
    M64 m;
    CVector v;
    int fl = 0;
    {
        SP s = Message_MsgGetPosition_MakeSharedPtr(&v);
        InvokeTargetByIdWithFileLine(self + 0x20, D_007F4440, 0x1CE, *(int*)o, s);
    }
    func_000DB420(&v, func_001DA790(func_001F9E20(self + 0xC0), v));
    if (v.z <= 0.0f && *(u8*)(self + 0x248) == 0) fl = 1;
    func_001FA0A0(&m);
    func_001FA0B0(&m, self + 0x250);
    func_001F9E80(&m, self + 0x260);
    *(int*)(o + 0x10) = 1;
    func_001FA490(o + 0x20, &m);
    *(int*)(o + 0x60) = fl;
    return 1;
}
