#include "common.h"
struct Obj { char pad[0x18]; s32 state; s32 arg; char pad20[0xC]; u8 pending; };
extern "C" void* D_00873A0C;
extern "C" void* D_00873380;
extern "C" void func_004FC220(Obj* o, s32 a);
extern "C" void* func_0034E200(void* p);
extern "C" void func_0034DD50(void* p);
extern "C" void func_0034E140();
extern "C" void* func_004FD360(void* p, s32 a);
extern "C" s32 func_006FF170(void* p, s32 a);
extern "C" void func_004FBE00(Obj* o, s32 a);
extern "C" void func_004FD200(void* p, s32 a);
extern "C" void func_004FC550(void* p);
extern "C" void func_004FC610(void* p);
extern "C" void func_004FC6B0(void* p);
extern "C" void func_004FC6F0(void* p, s32 a);
extern "C" void func_004FC7A0(void* p);
extern "C" void func_004FC8F0(void* p);
extern "C" void func_004FC990(void* p);
extern "C" void func_004FC9D0(void* p, s32 a);
extern "C" void func_004FCAD0(void* p);
extern "C" void func_004FCC20(void* p);
extern "C" void func_004FCC80(void* p);
extern "C" void func_004FCCC0(void* p, s32 a);
extern "C" void func_004FCD50(void* p);
extern "C" void func_004FCE30(void* p);
extern "C" void func_004FCF00(void* p);
extern "C" void func_004FD000(void* p);
extern "C" void func_004FD050(void* p);
extern "C" void func_004FD090(void* p, s32 a);
extern "C" void func_004FD0F0(void* p);
extern "C" void func_004FD1A0(void* p);
extern "C" void func_004FD1F0(void* p);
extern "C" void func_004FB640(Obj* o) {
    func_004FC220(o, 0);
    switch (o->state) {
    case 0x1: func_004FC550(D_00873A0C); break;
    case 0x10: func_004FC610(D_00873A0C); break;
    case 0x20: func_0034DD50(func_0034E200(D_00873380)); func_004FC6B0(D_00873A0C); break;
    case 0x30: func_004FC6F0(D_00873A0C, o->arg); break;
    case 0x40: func_0034E140(); func_004FC7A0(D_00873A0C); break;
    case 0x100:
        if (o->pending && func_006FF170(func_004FD360(D_00873A0C, -1), 6)) {
            func_004FBE00(o, 0xB);
            func_004FD200(D_00873A0C, 6);
            o->pending = 0;
        } else {
            func_004FC8F0(D_00873A0C);
        }
        break;
    case 0x200: func_0034DD50(func_0034E200(D_00873380)); func_004FC990(D_00873A0C); break;
    case 0x300: func_004FC9D0(D_00873A0C, o->arg); break;
    case 0x400: func_0034DD50(func_0034E200(D_00873380)); func_004FCAD0(D_00873A0C); break;
    case 0x1000: func_004FCC20(D_00873A0C); break;
    case 0x2000: func_004FCC80(D_00873A0C); break;
    case 0x3000: func_004FCCC0(D_00873A0C, o->arg); break;
    case 0x4000: func_004FCD50(D_00873A0C); break;
    case 0x5000: func_004FCE30(D_00873A0C); break;
    case 0x6000: func_004FCF00(D_00873A0C); break;
    case 0x10000: func_004FD000(D_00873A0C); break;
    case 0x20000: func_004FD050(D_00873A0C); break;
    case 0x30000: func_004FD090(D_00873A0C, o->arg); break;
    case 0x40000: func_004FD0F0(D_00873A0C); break;
    case 0x100000: func_004FD1A0(D_00873A0C); break;
    case 0x1000000: func_004FD1F0(D_00873A0C); break;
    }
}
