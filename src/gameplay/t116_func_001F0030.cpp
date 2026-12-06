#include "common.h"
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void add() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct SP2 { void* px; SC pn; SP2(const SP& o) : px(o.px), pn(o.pn) {} };
struct CO_000F98C0_000D2760 {
    u32 f; u32 n; char* p;
    CO_000F98C0_000D2760(const CO_000F98C0_000D2760&);
    ~CO_000F98C0_000D2760();
};
typedef CO_000F98C0_000D2760 Str;
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class UnkVirt_001F0030 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int v4(); };
struct Nd { char pad[0xC]; Nd* up; };
struct Q { int x0; Nd* x4; int x8; char* xC; int x10; };
extern "C" UnkVirt_001F0030* func_001F12D0(Nd*);
extern "C" char* func_00201C00(void*);
extern "C" int func_001FF1D0(int, int);
extern "C" CVector func_001F11E0(int);
extern "C" Str func_00201C10(void*);
extern "C" SP Message_MsgHitRigidBody_MakeSharedPtr(Str, Str, const CVector&);
extern "C" int func_0010BB70(char*);
extern "C" void InvokeTargetByIdWithFileLine(char*, const char*, int, int, SP2);
extern "C" char D_007BE850[];
extern "C" void EntityUnit_SendMsgHitRigidBody(char* self, Q* q) {
    Nd* n = q->x4;
    while (n->up) n = n->up;
    UnkVirt_001F0030* s2 = func_001F12D0(n);
    if (s2) {
        char* s1 = func_00201C00(s2);
        char* s0 = func_00201C00(*(void**)(self + 8));
        if (s1 && s0) {
            if (*(int*)(s1 + 0xC) == 0) return;
            int a = (*(UnkVirt_001F0030**)(self + 8))->v4();
            int b = s2->v4();
            if (func_001FF1D0(a, b)) {
                const CVector& v = func_001F11E0(q->x10);
                InvokeTargetByIdWithFileLine(s1, D_007BE850, 0x3E, func_0010BB70(s0),
                    Message_MsgHitRigidBody_MakeSharedPtr(func_00201C10(*(void**)(self + 8)), func_00201C10(s2), v));
            }
        }
    }
    *(s16*)(q->xC + 0x96) = 0;
}
/* EntityUnit_SendMsgHitRigidBody was func_001F0030 (address 0x001F0030); evidence: analysis/naming/names.csv */
