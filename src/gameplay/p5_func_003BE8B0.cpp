#include "common.h"
struct Str { u32 w[3]; };
class UnkVirt_003BE8B0 {
public:
    virtual void v0();
    virtual const char** v1();
};
struct Node {
    char pad[0x18];
    UnkVirt_003BE8B0* o;
};
struct It {
    Node* n;
    It(Node* p) : n(p) {}
};
extern "C" char* D_00871D3C;
extern "C" char D_007F1DD0[];
extern "C" const char* D_007A6000[];
extern "C" const char* D_007AE870[];
extern "C" void* func_00164070(void);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_000DCC90(Str*, const char*);
extern "C" void func_000D2760(Str*, s32);
extern "C" void func_0016E760(void*, Str*);
extern "C" It func_00176AD0(void*, Str*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_00176A80(UnkVirt_003BE8B0**);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_003BE8B0(u8* self) {
    void* pl = func_00164070();
    if (func_001856C0(pl, 0x36) == 0) {
        Str t;
        func_000DCC90(&t, D_00871D3C);
        func_0016E760(pl, &t);
        func_000D2760(&t, -1);
        return;
    }
    u8 ok = 0;
    Str s;
    func_000DCC90(&s, D_007F1DD0);
    It it = func_00176AD0(self + 0x38, &s);
    if (it.n != (Node*)(self + 0x3C)) {
        UnkVirt_003BE8B0* o = it.n->o;
        const char** p = o ? o->v1() : &D_007A6000[0];
        if (func_00681890(*p, D_007AE870[0]) == 0) {
            ok = (u8)func_00176A80(&it.n->o);
        }
    }
    func_000D2760(&s, -1);
    if (!ok) {
        func_0016E2C0(pl, 0xC4);
    }
    self[0x68] = 0;
    self[0x69] = 0;
    self[0x6A] = 0;
}
