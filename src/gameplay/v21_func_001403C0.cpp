#include "common.h"
#define OT_NULL 0x01000001
#define OT_CLOSURE 0x08000100
#define OT_STRING 0x08000010
#define SQOBJECT_REF_COUNTED 0x08000000
class SQRefBase { public: virtual ~SQRefBase(); virtual void Release(); };
class SQRefCounted : public SQRefBase { public: u32 _uiRef; };
struct SQString : SQRefCounted { char p[0x1C - 8]; char _val[1]; };
struct SQTable;
struct SQClass;
struct SQClosure;
struct SQFunctionProto;
union SQObjectValue { f32 fFloat; SQRefCounted* pRefCounted; SQTable* pTable; SQString* pString; SQClass* pClass; SQClosure* pClosure; SQFunctionProto* pFunctionProto; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = OT_NULL; _unVal.pRefCounted = 0; }
    SQObjectPtr(SQString* x) { _type = OT_STRING; _unVal.pString = x; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
    SQObjectPtr(SQClosure* x) { _type = OT_CLOSURE; _unVal.pClosure = x; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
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
struct SQVM { char p[0x80]; SQSharedState* _sharedstate; };
typedef s32 (*SQREADFUNC)(void*, void*, s32);
extern "C" {
extern char D_007ABC60[], D_007ABCB0[];
void func_00135B70(SQVM* v, const char* fmt, ...);
s32 func_00140FD0(SQVM* v, void* up, SQREADFUNC read, SQObjectPtr& ret);
void* func_0013EAD0(s32 size);
void* func_0010B540(s32 size, void* p);
void SQClosure_Construct(void* p, SQSharedState* ss, SQFunctionProto* f);
}
static inline bool SafeRead(SQVM* v, SQREADFUNC read, void* up, void* dest, s32 size) {
    if (size && read(up, dest, size) != size) {
        func_00135B70(v, D_007ABC60);
        return false;
    }
    return true;
}
static inline bool CheckTag(SQVM* v, SQREADFUNC read, void* up, s32 tag) {
    s32 t;
    if (!SafeRead(v, read, up, &t, sizeof(t))) return false;
    if (t != tag) {
        func_00135B70(v, D_007ABCB0);
        return false;
    }
    return true;
}
static inline SQClosure* Create(SQSharedState* ss, SQFunctionProto* func) {
    s32 size = 0x34;
    SQClosure* nc = (SQClosure*)func_0013EAD0(size);
    void* p = func_0010B540(size, nc);
    if (p) SQClosure_Construct(p, ss, func);
    return nc;
}
extern "C" bool func_001403C0(SQVM* v, void* up, SQREADFUNC read, SQObjectPtr& ret) {
    if (!CheckTag(v, read, up, 0x53514952)) return false;
    if (!CheckTag(v, read, up, 1)) return false;
    SQObjectPtr func;
    if (!func_00140FD0(v, up, read, func)) return false;
    if (!CheckTag(v, read, up, 0x5441494C)) return false;
    ret = Create(v->_sharedstate, func._unVal.pFunctionProto);
    return true;
}
