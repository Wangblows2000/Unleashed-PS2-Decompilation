#include "common.h"
extern "C" void func_000D2F60(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D3120(void*, int);
extern "C" void func_000D2F90();
extern "C" u8 D_008771D0[];
extern "C" u8 D_00886970[];
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" u8 D_00871A40;
extern "C" f32 D_008709B0;
class C_Unk00330F00 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct Inner { char pad[0x34]; C_Unk00330F00* o; };
struct Outer { char pad[4]; Inner* in; };
extern "C" void func_00330F00(Outer* s) {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00886970);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 11);
    if (D_00871A40) {
        C_Unk00330F00* o = s->in->o;
        if (o) o->v3(D_008709B0);
    }
}
