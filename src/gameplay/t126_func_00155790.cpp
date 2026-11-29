#include "common.h"
class UnkVirt_00155790 { public: virtual ~UnkVirt_00155790(); virtual void Release(); u32 _uiRef; };
struct SQArray;
struct SQInstance;
struct SQWeakRef;
struct SQTable;
union SQObjectValue {
    UnkVirt_00155790* pRefCounted;
    SQArray* pArray;
    SQInstance* pInstance;
    SQWeakRef* pWeakRef;
    SQTable* pTable;
    s32 nInteger;
    f32 fFloat;
};
struct SQObject { u32 _type; SQObjectValue _unVal; };
struct SQObjectPtr : SQObject {
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType;
        SQObjectValue unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & 0x08000000) && --unOldVal.pRefCounted->_uiRef == 0) unOldVal.pRefCounted->Release();
        return *this;
    }
};
struct SQWeakRef { char p0[0xC]; SQObjectPtr _obj; };
static inline const SQObjectPtr& realval(const SQObjectPtr& o) { return o._type != 0x08010000 ? o : o._unVal.pWeakRef->_obj; }
struct SQArray {
    char p0[0x18]; SQObjectPtr* _vals; s32 _size;
    bool Get(s32 nidx, SQObjectPtr& val) {
        if (nidx >= 0 && nidx < _size) {
            SQObjectPtr& o = _vals[nidx];
            val = realval(o);
            return true;
        }
        return false;
    }
};
struct SQClass { char p0[0x18]; SQTable* _members; char p1C[0x10]; char _methods[4]; };
extern "C" bool func_0014B650(SQTable* t, const SQObjectPtr& k, SQObjectPtr& v);
extern "C" void func_0011A890(SQObjectPtr* d, const SQObjectPtr* s);
extern "C" SQObjectPtr* func_0011A920(void* v, u32 i);
extern "C" void func_00118C60(SQObjectPtr* d, const SQObjectPtr* s);
struct SQInstance {
    char p0[0x1C]; SQClass* _class; char p20[0xC]; SQObjectPtr _values[1];
    bool Get(const SQObjectPtr& key, SQObjectPtr& val) {
        if (func_0014B650(_class->_members, key, val)) {
            if (val._unVal.nInteger & 0x02000000) {
                SQObjectPtr& o = _values[val._unVal.nInteger & 0x00FFFFFF];
                func_0011A890(&val, &realval(o));
            } else {
                func_00118C60(&val, func_0011A920(_class->_methods, val._unVal.nInteger & 0x00FFFFFF));
            }
            return true;
        }
        return false;
    }
};
struct SQVM { char p0[0x18]; SQObjectPtr* _stk; char p1C[0x18]; s32 _stackbase; u32 rt_type; SQTable* _roottable; };
extern "C" bool func_00155A60(SQVM* vm, const SQObjectPtr& self, const SQObjectPtr& key, SQObjectPtr& dest, int raw);
extern "C" bool func_00155790(SQVM* vm, const SQObjectPtr& self, const SQObjectPtr& key, SQObjectPtr& dest, int raw, int fetchroot) {
    switch (self._type) {
    case 0x0A000020:
        if (func_0014B650(self._unVal.pTable, key, dest)) return true;
        break;
    case 0x08000040:
        if (key._type & 0x04000000) {
            return self._unVal.pArray->Get(key._type == 0x05000004 ? (s32)key._unVal.fFloat : key._unVal.nInteger, dest);
        }
        break;
    case 0x0A008000:
        if (self._unVal.pInstance->Get(key, dest)) return true;
        break;
    default:
        break;
    }
    if (func_00155A60(vm, self, key, dest, raw)) return true;
    if (fetchroot) {
        SQObjectPtr& s0 = *(SQObjectPtr*)((vm->_stackbase << 3) + (int)vm->_stk);
        if (s0._unVal.nInteger == self._unVal.nInteger && self._type == s0._type) {
            return func_0014B650(vm->_roottable, key, dest);
        }
    }
    return false;
}
