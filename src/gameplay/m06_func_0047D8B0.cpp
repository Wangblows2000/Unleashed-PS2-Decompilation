#include "common.h"
class UnkVirt_0047D8B0 { public: virtual void v0(); virtual int v1(); virtual int v2(); };
extern "C" UnkVirt_0047D8B0* func_004FA780();
extern "C" void func_0047DAD0(void*, int);
extern "C" void func_0047DB10(void*, int);
extern "C" void func_0047DB30(void*, int);
extern "C" void func_0047DB50(void*, int);
extern "C" void func_0047DB60(void*, int);
extern "C" void func_0047DB80(void*, int);
extern "C" void func_0047DBA0(void*, int);
extern "C" void func_0047D8B0(void* s) {
    UnkVirt_0047D8B0* o = func_004FA780();
    switch (o->v1()) {
    case 0: func_0047DAD0(s, 0); func_0047DB10(s, 0); break;
    case 1: func_0047DAD0(s, 1); func_0047DB10(s, 1); break;
    case 4: func_0047DAD0(s, 4); func_0047DB10(s, 1); break;
    case 2: func_0047DAD0(s, 3); func_0047DB10(s, 1); break;
    case 3: func_0047DAD0(s, 6); func_0047DB10(s, 1); break;
    case 5: func_0047DAD0(s, 5); func_0047DB10(s, 1); break;
    default: func_0047DAD0(s, 1); func_0047DB10(s, 1); break;
    }
    switch (o->v2()) {
    case 0: func_0047DB30(s, 0); break;
    case 1: func_0047DB30(s, 1); break;
    case 2: func_0047DB30(s, 2); break;
    default: func_0047DB30(s, 1); break;
    }
    func_0047DB50(s, 1);
    func_0047DB60(s, 1);
    func_0047DB80(s, 0);
    func_0047DBA0(s, 0);
}
