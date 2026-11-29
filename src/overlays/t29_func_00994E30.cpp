#include "common.h"
struct Q { f32 a; s32 b; Q() { *(s32*)&a = 0; b = 0; } };
struct CO_0098F410_0098F3A0 {
    char pad[0xC];
    CO_0098F410_0098F3A0(const CO_0098F410_0098F3A0& o);
    ~CO_0098F410_0098F3A0();
};
class UnkVirt_00994E30 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual f32 v1();
};
class T : public UnkVirt_00994E30 {
public:
    char p0[0x520 - 0x20];
    char u520[0x5A0 - 0x520];
    char u5A0[0x820 - 0x5A0];
    s32 u820;
    char p1[0x828 - 0x824];
    char u828[0x840 - 0x828];
    f32 u840;
    void* u844;
};
extern "C" char D_009991F0[];
extern "C" void func_00161D50(void* a, Q* q);
extern "C" void func_00279180(T*);
extern "C" void func_00994F90(T*, s32);
extern "C" void func_00995A00(T*, void*, s32, s32);
extern "C" void func_00995550(T*);
extern "C" const CO_0098F410_0098F3A0* func_00164120(void*);
extern "C" s32 func_0098F0E0(const CO_0098F410_0098F3A0*, const char*);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_00388EA0(void* a, void* b);
extern "C" void func_00994E30(T* s, f32 v) {
    Q q;
    q.a = v;
    func_00161D50(s->u5A0, &q);
    func_00279180(s);
    func_00994F90(s, 1);
    func_00995A00(s, s->u828, 1, 0);
    func_00995550(s);
    if (s->u820 == 0) {
        CO_0098F410_0098F3A0 n(*func_00164120(s->u5A0));
        if (func_0098F0E0(&n, D_009991F0) == 0) {
            if ((s->u840 -= func_001EC4E0(s->v1())) < 0.0f) s->u820 = 1;
        }
    }
    if (s->u844) func_00388EA0(s->u844, s->u520);
}
