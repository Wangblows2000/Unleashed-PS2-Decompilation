#include "common.h"
class UnkVirt_000E7DC0 { public: char pad[0x1C]; virtual ~UnkVirt_000E7DC0(); };
extern "C" void* func_000E77B0();
extern "C" void func_001EED80(void*);
extern "C" void func_00324AA0();
extern "C" void* func_001F7740();
extern "C" void func_001F7990(void*);
extern "C" void func_001F7710();
extern "C" void func_0025A2C0(void*);
extern "C" void func_000E8400(void*);
extern "C" void func_000FC870();
extern "C" void* func_000E8050();
extern "C" void func_002AF9A0(void*);
extern "C" void func_000E7D60(void*);
extern "C" void* func_000E59B0();
extern "C" void func_000D3100(void*);
extern "C" void func_001ECED0(void*);
extern "C" void func_000D9040(void*);
extern "C" void func_000E5B40(void*);
extern "C" void func_00110340();
extern "C" void func_000E8040(void*, s32);
extern "C" char D_0087C320[];
extern "C" s32 func_000E6890(void*);
extern "C" void func_000E6880(void*, s32);
extern "C" void func_002A6A30();
extern "C" void func_001EC880(void*);
extern "C" void* func_000E7FB0();
extern "C" void* func_000E7FA0(void*);
extern "C" void* func_000E7F90(void*);
extern "C" void func_002C1300(void*);
extern "C" void func_002C4C20(void*);
extern "C" void func_002C5520(void*, s32);
extern "C" char D_0087F7B0[];
extern "C" void func_0010D210(void*, s32);
extern "C" void func_0010D4A0(void*, s32);
struct TE7DC0 {
    char pad0[4];
    s32 i4;
    char pad8[0x58 - 8];
    s32 i58;
    char pad5C[0x6EC - 0x5C];
    char o6EC[0x6F8 - 0x6EC];
    UnkVirt_000E7DC0* p6F8;
    char pad6FC[0x7E4 - 0x6FC];
    s32 i7E4;
};
extern "C" void MActionSonic_vfunc02(TE7DC0* s) {
    func_001EED80(func_000E77B0());
    func_00324AA0();
    if (s->p6F8) {
        delete s->p6F8;
        s->p6F8 = 0;
    }
    func_001F7990(func_001F7740());
    func_001F7710();
    func_0025A2C0(s->o6EC);
    func_000E8400(s);
    func_000FC870();
    s->i4 = 0;
    func_002AF9A0(func_000E8050());
    func_000E7D60(s);
    func_000D3100(func_000E59B0());
    func_001ECED0(func_000E77B0());
    func_000D9040(s);
    func_000E5B40(s);
    func_00110340();
    func_000E8040(s, 0x3C);
    func_000E6880(D_0087C320, func_000E6890(D_0087C320));
    func_002A6A30();
    func_001EC880(func_000E77B0());
    if (func_000E7FA0(func_000E7FB0())) {
        func_002C1300(func_000E7FA0(func_000E7FB0()));
    }
    if (func_000E7F90(func_000E7FB0())) {
        func_002C4C20(func_000E7F90(func_000E7FB0()));
        func_002C5520(func_000E7F90(func_000E7FB0()), 0);
    }
    if (s->i58 == 4) {
        func_0010D210(D_0087F7B0, s->i7E4);
        func_0010D4A0(D_0087F7B0, 0);
    }
}
/* MActionSonic_vfunc02 was func_000E7DC0 (address 0x000E7DC0); evidence: analysis/naming/names.csv */
