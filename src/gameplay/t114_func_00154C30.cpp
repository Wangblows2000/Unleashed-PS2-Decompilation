#include "common.h"
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    virtual void Release();
    u32 _uiRef;
};
union SQObjectValue { SQRefCounted* pRefCounted; s32 nInteger; f32 fFloat; };
struct SQObject {
    u32 _type;
    SQObjectValue _unVal;
};
struct SQObjectPtr;
extern "C" SQObjectPtr* func_0011A890(SQObjectPtr*, const SQObject*);
extern "C" SQObjectPtr* func_00118C60(SQObjectPtr*, const SQObjectPtr*);
struct SQObjectPtr : SQObject {
    SQObjectPtr(SQRefCounted* x) {
        _type = 0x0A008000;
        _unVal.pRefCounted = x;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
    }
    ~SQObjectPtr() {
        if ((_type & 0x08000000) && (--_unVal.pRefCounted->_uiRef) == 0) _unVal.pRefCounted->Release();
    }
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType = _type;
        SQObjectValue unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & 0x08000000) && (--unOldVal.pRefCounted->_uiRef) == 0) unOldVal.pRefCounted->Release();
        return *this;
    }
    void assign(const SQObject& o) { func_0011A890(this, &o); }
    void assign(const SQObjectPtr& o) { func_00118C60(this, &o); }
};
struct SQClassMember { SQObjectPtr val; SQObjectPtr attrs; };
struct SQVec { SQClassMember* _vals; };
extern "C" SQClassMember* func_0011A920(SQVec*, u32);
struct Hd { unsigned idx : 24; unsigned hi : 8; };
struct SQWeakRef { char pad[0xC]; SQObject _obj; };
struct SQClass;
extern "C" SQRefCounted* func_00122700(SQClass*);
extern "C" u32 func_0014B650(void* t, const SQObjectPtr& key, SQObjectPtr& val);
struct SQClass {
    char pad[0x18];
    void* _members;
    char pad1C[4];
    SQVec _defaultvalues;
    char pad24[8];
    SQVec _methods;
    bool Get(const SQObjectPtr& key, SQObjectPtr& val) {
        if (func_0014B650(_members, key, val)) {
            if (val._unVal.nInteger & 0x02000000) {
                SQObjectPtr& o = func_0011A920(&_defaultvalues, ((Hd&)val._unVal).idx)->val;
                val.assign(o._type != 0x08010000 ? (SQObject&)o : ((SQWeakRef*)o._unVal.pRefCounted)->_obj);
            } else {
                val.assign(func_0011A920(&_methods, ((Hd&)val._unVal).idx)->val);
            }
            return true;
        }
        return false;
    }
};
struct SQSharedState { char pad[0x34]; SQObjectPtr _constructoridx; };
struct SQVM { char pad[0x80]; SQSharedState* _sharedstate; };
extern SQObjectPtr D_00872DC0;
extern "C" s32 func_00154C30(SQVM* v, SQClass* theclass, SQObjectPtr& inst, SQObjectPtr& constructor) {
    inst = SQObjectPtr(func_00122700(theclass));
    if (!theclass->Get(v->_sharedstate->_constructoridx, constructor)) {
        constructor = D_00872DC0;
    }
    return 1;
}
