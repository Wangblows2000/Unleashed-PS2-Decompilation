#include "common.h"
#define V(n) virtual void v##n();
class UnkVirt_00377F70 { public:
 V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
 V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35)
 virtual void v36(int);
};
extern "C" UnkVirt_00377F70* func_00164070();
extern "C" void func_001856D0(void*, int);
extern "C" int func_00178630(void*, int);
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E5F0(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_002D62C0(void*, int);
extern "C" void func_00176D50(void*);
extern int D_00871B78;
extern "C" void func_00377F70(unsigned char* a) {
    char t[16];
    UnkVirt_00377F70* o = func_00164070();
    func_001856D0(o, 0x46);
    func_001856D0(o, 5);
    a[0x70] = 0;
    if (func_00178630((char*)o + 0x120, 7)) a[0x70] = 1;
    if (a[0x70]) func_0016E2C0(o, 0xD); else func_0016E2C0(o, 0xC);
    func_000DCC90(t, D_00871B78);
    func_0016E5F0(o, t);
    func_000D2760(t, -1);
    func_002D62C0((char*)o + 0x3FC, 9);
    o->v36(0xD);
    func_00176D50(a);
}
