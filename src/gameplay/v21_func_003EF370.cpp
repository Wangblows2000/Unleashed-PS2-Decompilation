#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimItemResult { public: char pad[0x180]; CC_GimItemResult(u8 a, u16 b); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
class CB { public: s64 use; s64 weak; virtual ~CB(); virtual void dispose(); virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC { CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); } };
struct SP { s32 p; SC c; };
struct O {
    char pad0[0x20];
    char log[0x1E5 - 0x20];
    u8 kind;
    u16 arg;
    void func_003EF700();
    void func_003EF880();
    void func_003EF920();
    void func_003EF9D0();
    void func_003EFAA0();
    void func_003EFB60();
    void func_003EFC20();
    void func_003EFCE0();
    void func_003EFD90();
};
typedef void (O::*PM)();
struct G { char pad[0x17C]; s32 v; };
extern G* D_00872F48;
extern "C" char D_0087F7B0[];
extern "C" char D_007F5318[];
extern "C" char D_007F5320[];
extern "C" char D_007F5330[];
extern "C" s32 func_0010D330(char* s);
extern "C" SP Message_MsgPlayCSD_MakeSharedPtr_5(char* a, char* b);
extern "C" void func_0010BD30(char* l, char* f, s32 line, s32 v, f32 t, SP sp);
extern "C" void func_003EF370(O* self) {
    PM tab[10] = { &O::func_003EF700, &O::func_003EF700, &O::func_003EF880, &O::func_003EF920, &O::func_003EF9D0,
                   &O::func_003EFAA0, &O::func_003EFB60, &O::func_003EFC20, &O::func_003EFCE0, &O::func_003EFD90 };
    (self->*tab[self->kind])();
    switch (self->kind) {
    case 2:
        if (func_0010D330(D_0087F7B0)) {
            new CC_GimItemResult(self->kind, self->arg);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (func_0010D330(D_0087F7B0)) {
            new CC_GimItemResult(self->kind, self->arg);
        } else {
            SP sp = Message_MsgPlayCSD_MakeSharedPtr_5(D_007F5318, D_007F5320);
            func_0010BD30(self->log, D_007F5330, 0x14A, D_00872F48->v, 0.0f, sp);
        }
        break;
    }
}
