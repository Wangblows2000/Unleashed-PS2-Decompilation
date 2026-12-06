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
struct SQVM {
    char pad[0x34];
    s32 _stackbase;
    SQObjectPtr _roottable;
};
extern "C" char D_007AB250[];
extern "C" SQObjectPtr& func_00157790(SQVM* v, s32 n);
extern "C" SQObjectPtr& func_00157770(SQVM* v, s32 n);
extern "C" s32 func_00119AD0(SQVM* v);
extern "C" void SQVM_Push(SQVM* v, const SQObjectPtr& o);
extern "C" void func_0011C7D0(SQVM* d, SQVM* s, s32 idx);
extern "C" s32 sq_call(SQVM* v, s32 n, s32 r, s32 e);
extern "C" s32 sq_throwerror(SQVM* v, const char* err);
static inline SQObjectPtr& stack_get(SQVM* v, s32 idx) {
    return idx >= 0 ? func_00157790(v, idx + v->_stackbase - 1) : func_00157770(v, idx);
}
extern "C" s32 _thread_call(SQVM* v) {
    SQObjectPtr o = stack_get(v, 1);
    if (o._type == 0x08001000) {
        s32 nparams = func_00119AD0(v);
        SQVM_Push((SQVM*)o._unVal.pRefCounted, ((SQVM*)o._unVal.pRefCounted)->_roottable);
        for (s32 i = 2; i < nparams + 1; i++) func_0011C7D0((SQVM*)o._unVal.pRefCounted, v, i);
        if (sq_call((SQVM*)o._unVal.pRefCounted, nparams, 1, 0) >= 0) {
            func_0011C7D0(v, (SQVM*)o._unVal.pRefCounted, -1);
            return 1;
        }
        return -1;
    }
    return sq_throwerror(v, D_007AB250);
}
/* _thread_call was func_00120810 (address 0x00120810); evidence: analysis/naming/names.csv */
