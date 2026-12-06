#include "common.h"
extern "C" void func_00517E30(void*, const void*);
class CVector { public: f32 x, y, z;
    CVector(const void* p) { func_00517E30(this, p); }
    virtual ~CVector() {} };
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
struct Q { f32 x, y, z, w; };
struct H2 { u16 a, b; };
extern "C" H2 D_00890DD0[];
extern "C" void* D_00872F48;
extern "C" char D_007EF110[];
extern "C" void func_001EF120(void*);
extern "C" void func_001EDFA0(void*);
extern "C" void func_001EDF80(void*, void*);
extern "C" Q func_00516E40(void*);
extern "C" SP Message_MsgSetRestartInfo_MakeSharedPtr(int*, const CVector&, const Q&);
extern "C" int func_001ED750(void*, int, int);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, int, SP);
extern "C" void func_00392910(void*);
extern "C" void GimRestartObject_SendRestartInfo(char* self) {
    if (*(int*)(self + 0x1B8) == 1) return;
    u8 i = 2;
    do {
        D_00890DD0[i] = D_00890DD0[i - 1];
        i--;
    } while (i > 0);
    D_00890DD0[0].a = *(u16*)(self + 0x1BC);
    D_00890DD0[0].b = *(u16*)(self + 0x1BE);
    func_001EF120(D_00872F48);
    func_001EDFA0(D_00872F48);
    func_001EDF80(D_00872F48, self + 0xC0);
    int n = 0;
    CVector o(self + 0x178);
    {
        SP r = Message_MsgSetRestartInfo_MakeSharedPtr(&n, o, func_00516E40(self + 0x184));
        InvokeTargetByIdWithFileLine(self + 0x20, D_007EF110, 0xF3, func_001ED750(D_00872F48, 0, 0), r);
    }
    func_00392910(self);
}
/* GimRestartObject_SendRestartInfo was func_00392730 (address 0x00392730); evidence: analysis/naming/names.csv */
