#include "common.h"
class UnkVirt_004A4EC0 {
public:
    char pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
};
struct S4A4EC0 {
    char pad[8];
    UnkVirt_004A4EC0* p8;
    s32 state;
    s32 x10;
    char pad14[8];
    void* credit;
};
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D9250(S4A4EC0*, s32);
extern "C" void func_000E4880(void*);
extern "C" void func_000E52E0(void*);
extern "C" void* func_000E5920();
extern "C" void func_000EF9B0(void*, void*);
extern "C" void* func_0040E580();
extern "C" void* func_0040E8D0(void*, s32);
extern "C" void* TCredit_Construct(void*);
extern "C" s32 func_004A2FC0(void*);
extern "C" void func_004A4B10(S4A4EC0*);
extern "C" s32 func_004A4EC0(S4A4EC0* self) {
    switch (self->state) {
    case 0: {
        func_004A4B10(self);
        func_000E52E0(func_000E5920());
        self->p8->v4();
        void* p = func_000D6BD0(0x4B8);
        if (p) p = TCredit_Construct(p);
        self->credit = p;
        self->x10 = 1;
        break;
    }
    case 1:
        self->x10 = 2;
        break;
    case 2:
        if (self->credit) {
            if (func_004A2FC0(self->credit)) {
                if (self->credit) func_000E4880(self->credit);
                self->credit = 0;
                void* s = func_0040E580();
                func_000EF9B0(s, func_0040E8D0(func_0040E580(), 0));
                func_000D9250(self, 0x13);
                return 2;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}
