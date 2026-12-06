#include "common.h"
#define OT_NULL 0x01000001
#define OT_CLASS 0x08004000
#define OT_STRING 0x08000010
#define SQOBJECT_REF_COUNTED 0x08000000
class SQRefBase { public: virtual ~SQRefBase(); virtual void Release(); };
class SQRefCounted : public SQRefBase { public: u32 _uiRef; };
struct SQString : SQRefCounted { char p[0x1C - 8]; char _val[1]; };
struct SQTable;
struct SQClass;
union SQObjectValue { f32 fFloat; SQRefCounted* pRefCounted; SQTable* pTable; SQString* pString; SQClass* pClass; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = OT_NULL; _unVal.pRefCounted = 0; }
    SQObjectPtr(SQString* x) { _type = OT_STRING; _unVal.pString = x; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
    SQObjectPtr(const SQObjectPtr& o) { _type = o._type; _unVal = o._unVal; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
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
struct SQSharedState;
struct SQClass { char p[0x44]; SQObjectPtr _attributes; };
struct SQVM { char p[0x30]; s32 _top; s32 _stackbase; char p38[8]; SQObjectPtr _lasterror; char p48[0x80 - 0x48]; SQSharedState* _sharedstate; };
extern "C" {
extern char D_007AAD80[], D_007AAA40[];
void func_00135B70(SQVM* v, const char* fmt, ...);
SQObjectPtr* func_00157790(SQVM* v, s32 n);
SQObjectPtr* func_00157770(SQVM* v, s32 n);
SQString* func_00135D70(SQVM* v, const SQObjectPtr& o);
const char* func_0014DF20(u32 type);
s32 func_00122C70(SQClass* c, const SQObjectPtr& key, SQObjectPtr& res);
void func_00157540(SQVM* v);
void SQVM_Push(SQVM* v, const SQObjectPtr& o);
SQString* func_0013EB80(SQSharedState* ss, const char* s, s32 len);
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
static inline s32 sq_throwerror(SQVM* v, const char* err) {
    v->_lasterror = SQObjectPtr(func_0013EB80(v->_sharedstate, err, -1));
    return -1;
}
extern "C" s32 sq_getattributes(SQVM* v, s32 idx) {
    SQObjectPtr* o = 0;
    if (!sq_aux_gettypedarg(v, idx, OT_CLASS, &o)) return -1;
    SQObjectPtr& key = *func_00157770(v, -1);
    SQObjectPtr attrs;
    if (key._type == OT_NULL) {
        attrs = o->_unVal.pClass->_attributes;
        func_00157540(v);
        SQVM_Push(v, attrs);
        return 0;
    } else if (func_00122C70(o->_unVal.pClass, key, attrs)) {
        func_00157540(v);
        SQVM_Push(v, attrs);
        return 0;
    }
    return sq_throwerror(v, D_007AAD80);
}
/* sq_getattributes was func_0011BD50 (address 0x0011BD50); evidence: analysis/naming/names.csv */
