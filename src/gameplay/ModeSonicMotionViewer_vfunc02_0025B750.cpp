#include "common.h"
class UnkVirt_0025B750 { public: char pad[0x1C]; virtual ~UnkVirt_0025B750() {} };
class UnkVirt_0025B750b { public: char pad[0x1C]; virtual ~UnkVirt_0025B750b() {} };
struct S { char p0[4]; int f4; char p8[4]; UnkVirt_0025B750* o0C; char p10[8]; void* f18; char p1c[0x10]; UnkVirt_0025B750b* o2C; };
static inline void dd(UnkVirt_0025B750* t) { if (t) delete t; }
static inline void dd(UnkVirt_0025B750b* t) { if (t) delete t; }
extern "C" void func_0025B8B0(void*);
extern "C" void func_000FD190(void*);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_000FC870();
extern "C" int func_000E5920();
extern "C" void func_000E53B0(int);
extern "C" int func_000E59B0();
extern "C" void func_000D3100(int);
extern "C" int func_000E77B0();
extern "C" void func_001ECED0(int);
extern "C" void func_001EC880(int);
extern "C" void func_000D9040(void*);
extern "C" void func_000E5B40(void*);
extern "C" void ModeSonicMotionViewer_vfunc02(S* p) {
    func_0025B8B0(p);
    if (p->o0C) { delete p->o0C; p->o0C = 0; }
    if (p->o2C) { delete p->o2C; p->o2C = 0; }
    if (p->f18) {
        func_000FD190(p->f18);
        if (p->f18) { func_000FD0C0(p->f18, 1); p->f18 = 0; }
    }
    func_000FC870();
    p->f4 = 0;
    func_000E53B0(func_000E5920());
    func_000D3100(func_000E59B0());
    func_001ECED0(func_000E77B0());
    func_001EC880(func_000E77B0());
    func_000D9040(p);
    func_000E5B40(p);
}
/* ModeSonicMotionViewer_vfunc02 was func_0025B750 (address 0x0025B750); evidence: analysis/naming/names.csv */
