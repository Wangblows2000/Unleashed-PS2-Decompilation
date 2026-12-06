#include "common.h"
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    virtual void Release();
    u32 _uiRef;
};
union SQObjectValue { SQRefCounted* pRefCounted; s32 nInteger; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr(const SQObjectPtr& o) {
        _type = o._type;
        _unVal = o._unVal;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
    }
    SQObjectPtr(SQRefCounted* s) {
        _type = 0x08000010;
        _unVal.pRefCounted = s;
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
};
struct SQWeakRef { void* vt; u32 _uiRef; void* _weakref; SQObjectPtr _obj; };
struct SQVM {
    char pad[0x34];
    s32 _stackbase;
    char pad38[8];
    SQObjectPtr _lasterror;
    char pad48[0x80 - 0x48];
    void* _sharedstate;
};
extern "C" char D_007AAD90[];
extern "C" SQObjectPtr& func_00157790(SQVM* v, s32 n);
extern "C" SQObjectPtr& func_00157770(SQVM* v, s32 n);
extern "C" SQRefCounted* func_0013EB80(void* ss, const char* s, s32 len);
extern "C" void SQVM_Push(SQVM* v, SQObjectPtr o);
static inline SQObjectPtr& stack_get(SQVM* v, s32 idx) {
    return idx >= 0 ? func_00157790(v, idx + v->_stackbase - 1) : func_00157770(v, idx);
}
static inline s32 sq_throwerror(SQVM* v, const char* err) {
    v->_lasterror = func_0013EB80(v->_sharedstate, err, -1);
    return -1;
}
extern "C" s32 sq_getweakrefval(SQVM* v, s32 idx) {
    SQObjectPtr& o = stack_get(v, idx);
    if (o._type != 0x08010000) {
        return sq_throwerror(v, D_007AAD90);
    }
    SQVM_Push(v, ((SQWeakRef*)o._unVal.pRefCounted)->_obj);
    return 0;
}
/* sq_getweakrefval was func_0011C530 (address 0x0011C530); evidence: analysis/naming/names.csv */
