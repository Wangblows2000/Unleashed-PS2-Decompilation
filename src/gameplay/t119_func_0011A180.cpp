#include "common.h"
#define OT_NULL 0x01000001
#define OT_TABLE 0x0A000020
#define OT_STRING 0x08000010
#define SQOBJECT_REF_COUNTED 0x08000000
class SQRefBase { public: virtual ~SQRefBase(); virtual void Release(); };
class SQRefCounted : public SQRefBase { public: u32 _uiRef; };
struct SQString : SQRefCounted { char p[0x1C - 8]; char _val[1]; };
struct SQTable;
union SQObjectValue { SQRefCounted* pRefCounted; SQTable* pTable; SQString* pString; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = OT_NULL; _unVal.pRefCounted = 0; }
    SQObjectPtr(SQString* x) { _type = OT_STRING; _unVal.pString = x; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
    ~SQObjectPtr() {
        if ((_type & SQOBJECT_REF_COUNTED) && (--_unVal.pRefCounted->_uiRef == 0)) _unVal.pRefCounted->Release();
    }
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType;
        SQObjectValue unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & SQOBJECT_REF_COUNTED) && (--unOldVal.pRefCounted->_uiRef == 0)) unOldVal.pRefCounted->Release();
        return *this;
    }
};
struct SQVM { char p[0x30]; s32 _top; s32 _stackbase; };
extern "C" {
extern char D_007AAAB0[], D_007AAA40[];
void func_00135B70(SQVM* v, const char* fmt, ...);
SQObjectPtr* func_00157790(SQVM* v, s32 n);
SQObjectPtr* func_00157770(SQVM* v, s32 n);
SQString* func_00135D70(SQVM* v, const SQObjectPtr& o);
const char* func_0014DF20(u32 type);
s32 func_0014B650(SQTable* t, const SQObjectPtr& key, SQObjectPtr& res);
void func_0014AE90(SQTable* t, const SQObjectPtr& key);
void func_001575E0(SQVM* v, s32 n);
}
static inline SQObjectPtr& stack_get(SQVM* v, s32 idx) { return (idx >= 0) ? *func_00157790(v, idx + v->_stackbase - 1) : *func_00157770(v, idx); }
static inline bool sq_aux_gettypedarg(SQVM* v, s32 idx, u32 type, SQObjectPtr** o) {
    *o = &stack_get(v, idx);
    if ((*o)->_type != type) {
        SQObjectPtr oval = func_00135D70(v, **o);
        func_00135B70(v, D_007AAA40, func_0014DF20(type), oval._unVal.pString->_val);
        return false;
    }
    return true;
}
extern "C" s32 func_0011A180(SQVM* v, s32 idx, s32 pushval) {
    if (v->_top - v->_stackbase < 2) { func_00135B70(v, D_007AAAB0); return -1; }
    SQObjectPtr* self;
    if (!sq_aux_gettypedarg(v, idx, OT_TABLE, &self)) return -1;
    SQObjectPtr& key = *func_00157770(v, -1);
    SQObjectPtr t;
    if (func_0014B650(self->_unVal.pTable, key, t)) {
        func_0014AE90(self->_unVal.pTable, key);
    }
    if (pushval != 0) {
        if (pushval)
            *func_00157770(v, -1) = t;
        else
            func_001575E0(v, 1);
    }
    return 0;
}
