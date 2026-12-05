#include "common.h"
/* Squirrel-style SQVM::Return (STRONG HYPOTHESIS by shape: refcount flag 0x08000000, null type 0x01000001,
   debug hook 'r', MAX_FUNC_STACKSIZE 0xFF). Names are placeholders. */
class UnkVirtBase_0014EBD0 { public: virtual void v0(); virtual void Release(); };
class UnkRC_0014EBD0 : public UnkVirtBase_0014EBD0 { public: u32 ref; };
union Val { UnkRC_0014EBD0* rc; f32 f; };
struct Obj {
    u32 type; Val val;
    Obj& operator=(const Obj& o) {
        u32 ot = type; Val ov = val;
        val = o.val; type = o.type;
        if (type & 0x08000000) val.rc->ref++;
        if ((ot & 0x08000000) && --ov.rc->ref == 0) ov.rc->Release();
        return *this;
    }
    void Null() {
        u32 ot = type; Val ov = val;
        type = 0x01000001; val.rc = 0;
        if ((ot & 0x08000000) && --ov.rc->ref == 0) ov.rc->Release();
    }
};
struct VArgs { u16 size; };
struct CallInfo { char p0[0xC]; s32 closure; char p1[0xC]; s32 prevstkbase; s32 prevtop; s32 target; s32 ncalls; s32 root; VArgs vargs; };
struct VM {
    char p0[0x18]; Obj* vals; char p1[0x14]; s32 top; s32 stackbase; char p2[0x18]; Obj debughook; char p3[8];
    CallInfo* calls; s32 ncalls; char p4[0x10]; CallInfo* ci;
};
extern "C" Obj D_00872DC0;
extern "C" void func_00154F10(VM*, s32, s32);
extern "C" void func_0014F640(VM*, VArgs*);
extern "C" bool func_0014EBD0(VM* vm, s32 arg0, s32 arg1, Obj* retval) {
    if (vm->debughook.type != 0x01000001 && *(s32*)&vm->debughook.val != vm->ci->closure) {
        for (s32 i = 0; i < vm->ci->ncalls; i++) func_00154F10(vm, 0x72, 0);
    }
    s32 broot = vm->ci->root;
    s32 last_top = vm->top;
    s32 target = vm->ci->target;
    s32 oldstackbase = vm->stackbase;
    vm->stackbase -= vm->ci->prevstkbase;
    vm->top = vm->stackbase + vm->ci->prevtop;
    if (vm->ci->vargs.size) func_0014F640(vm, &vm->ci->vargs);
    vm->ncalls--;
    if (vm->ncalls) vm->ci = &vm->calls[vm->ncalls - 1]; else vm->ci = 0;
    if (broot) {
        if (arg0 != 0xFF) *retval = vm->vals[oldstackbase + arg1];
        else *retval = D_00872DC0;
    } else {
        if (target != -1) {
            if (arg0 != 0xFF) vm->vals[vm->stackbase + target] = vm->vals[oldstackbase + arg1];
            else vm->vals[vm->stackbase + target] = D_00872DC0;
        }
    }
    while (last_top >= vm->top) vm->vals[last_top--].Null();
    return broot ? true : false;
}
