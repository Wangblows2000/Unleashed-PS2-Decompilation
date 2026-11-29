#include "common.h"
class UnkVirt_001503E0 { public: virtual void v0(); virtual void Release(); u32 _uiRef; };
union Val { UnkVirt_001503E0* pRefCounted; f32 fFloat; s32 nInteger; };
struct Obj {
    u32 _type; Val _unVal;
    Obj& operator=(const Obj& o) {
        u32 tOldType; Val unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = o._unVal;
        _type = o._type;
        if (_type & 0x08000000) { _unVal.pRefCounted->_uiRef++; }
        if ((tOldType & 0x08000000) && ((--unOldVal.pRefCounted->_uiRef) <= 0)) { unOldVal.pRefCounted->Release(); }
        return *this;
    }
};
struct CI { char pad[0x30]; u16 size; u16 base; };
extern "C" char D_007AC2D0[];
extern "C" char D_007AC300[];
extern "C" char D_007AC320[];
struct VM { char pad[0x24]; Obj* vargs; };
extern "C" void func_00135B70(VM* vm, const char* s, ...);
extern "C" char* func_0014DF20(u32 t);
inline const char* GetTypeName(const Obj& o) { return func_0014DF20(o._type); }
extern "C" bool func_001503E0(VM* vm, Obj& target, Obj& index, CI* ci) {
    if (ci->size == 0) {
        func_00135B70(vm, D_007AC2D0);
        return false;
    }
    if (!(index._type & 0x04000000)) {
        func_00135B70(vm, D_007AC300, GetTypeName(index));
        return false;
    }
    s32 idx = (index._type == 0x05000004) ? (s32)index._unVal.fFloat : index._unVal.nInteger;
    if (idx < 0 || idx >= ci->size) { func_00135B70(vm, D_007AC320); return false; }
    target = vm->vargs[ci->base + idx];
    return true;
}
