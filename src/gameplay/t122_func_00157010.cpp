#include "common.h"
class UnkRefBase_00157010 { public: virtual ~UnkRefBase_00157010(); virtual void Release() = 0; };
class UnkRef_00157010 : public UnkRefBase_00157010 { public: u32 _uiRef; };
union ObjVal { UnkRef_00157010* p; f32 f; };
struct ObjPtr {
    u32 _type;
    ObjVal _unVal;
    ObjPtr() { _type = 0x01000001; _unVal.p = 0; }
    ~ObjPtr() { if ((_type & 0x08000000) && (--_unVal.p->_uiRef) == 0) _unVal.p->Release(); }
    ObjPtr& operator=(const ObjPtr& obj) {
        u32 tOldType;
        ObjVal unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.p->_uiRef++;
        if ((tOldType & 0x08000000) && (--unOldVal.p->_uiRef) == 0) unOldVal.p->Release();
        return *this;
    }
};
struct VM { char p0[0x18]; ObjPtr* m18; char p1[0x30 - 0x1C]; s32 m30; };
extern "C" {
bool func_00150C40(VM* vm, ObjPtr& closure, s32 target, s32 nargs, s32 stackbase, ObjPtr& outres, u32 raiseerror, s32 et);
bool func_001550D0(VM* vm, void* nclosure, s32 nargs, s32 stackbase, ObjPtr& outres, bool& suspend);
bool func_00154C30(VM* vm, void* cls, ObjPtr& inst, ObjPtr& constr);
}
extern "C" bool func_00157010(VM* vm, ObjPtr& closure, s32 nparams, s32 stackbase, ObjPtr& outres, u32 raiseerror) {
    switch (closure._type) {
    case 0x08000100:
        return func_00150C40(vm, closure, vm->m30 - nparams, nparams, stackbase, outres, raiseerror, 0);
        break;
    case 0x08000200: {
        bool suspend;
        return func_001550D0(vm, closure._unVal.p, nparams, stackbase, outres, suspend);
        }
        break;
    case 0x08004000: {
        ObjPtr constr;
        ObjPtr temp;
        func_00154C30(vm, closure._unVal.p, outres, constr);
        if (constr._type != 0x01000001) {
            vm->m18[stackbase] = outres;
            return func_00157010(vm, constr, nparams, stackbase, temp, raiseerror);
        }
        return true;
        }
        break;
    default:
        return false;
    }
    return true;
}
