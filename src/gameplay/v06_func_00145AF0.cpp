#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void* func_0013EAD0(u32 n);
class SQRefCounted {
public:
    SQRefCounted() : _uiRef(0), _weakref(0) {}
    virtual ~SQRefCounted();
    u32 _uiRef; void* _weakref;
    virtual void Release();
};
union SQObjectValue { SQRefCounted* pRefCounted; f32 fFloat; };
#define ISREFCOUNTED(t) ((t) & 0x08000000)
struct SQObjectPtr {
    u32 _type; SQObjectValue _unVal;
    SQObjectPtr() { _type = 0x01000001; _unVal.pRefCounted = 0; }
    SQObjectPtr(SQRefCounted* p, u32 t) { _type = t; _unVal.pRefCounted = p; if (ISREFCOUNTED(_type)) _unVal.pRefCounted->_uiRef++; }
    ~SQObjectPtr() { if (ISREFCOUNTED(_type) && (--_unVal.pRefCounted->_uiRef == 0)) _unVal.pRefCounted->Release(); }
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType; SQObjectValue unOldVal;
        tOldType = _type; unOldVal = _unVal;
        _unVal = obj._unVal; _type = obj._type;
        if (ISREFCOUNTED(_type)) _unVal.pRefCounted->_uiRef++;
        if (ISREFCOUNTED(tOldType) && (--unOldVal.pRefCounted->_uiRef == 0)) unOldVal.pRefCounted->Release();
        return *this;
    }
};
struct sqvector { void* _vals; u32 _size; u32 _allocated; sqvector() { _vals = 0; _size = 0; _allocated = 0; } };
struct SQSharedState { char pad[0x3C]; void* _gc_chain; };
extern "C" void func_00149E70(void* chain, void* c);
class SQCollectable : public SQRefCounted {
public:
    SQCollectable* _next; SQCollectable* _prev; SQSharedState* _sharedstate;
    SQCollectable() {}
    virtual void Release();
};
class SQNativeClosure : public SQCollectable {
public:
    s32 _nparamscheck; sqvector _typecheck; sqvector _outervalues; SQObjectPtr _env; void* _function; SQObjectPtr _name;
    SQNativeClosure(SQSharedState* ss, void* func) {
        _function = func; _next = 0; _prev = 0; _sharedstate = ss;
        func_00149E70(&ss->_gc_chain, this);
    }
    virtual void Release();
};
class CC_SQTable { public: char pad[0x18]; void* _delegate; char pad2[0x10]; CC_SQTable(SQSharedState* ss, s32 n); };
inline CC_SQTable* TableCreate(SQSharedState* ss, s32 n) {
    CC_SQTable* t = (CC_SQTable*)func_0013EAD0(0x2C);
    new (t) CC_SQTable(ss, n);
    t->_delegate = 0;
    return t;
}
inline SQNativeClosure* NCCreate(SQSharedState* ss, void* f) {
    SQNativeClosure* nc = (SQNativeClosure*)func_0013EAD0(0x48);
    new (nc) SQNativeClosure(ss, f);
    return nc;
}
struct SQRegFunction { const char* name; void* f; s32 nparamscheck; const char* typemask; };
extern "C" SQRefCounted* func_0013EB80(SQSharedState* ss, const char* s, s32 len);
extern "C" s32 func_001458A0(sqvector* tc, const char* mask);
extern "C" void func_0014B7D0(CC_SQTable* t, const SQObjectPtr& k, const SQObjectPtr& v);
extern "C" CC_SQTable* func_00145AF0(SQSharedState* ss, SQRegFunction* funcz) {
    s32 i = 0;
    CC_SQTable* t = TableCreate(ss, 0);
    while (funcz[i].name != 0) {
        SQNativeClosure* nc = NCCreate(ss, funcz[i].f);
        nc->_nparamscheck = funcz[i].nparamscheck;
        nc->_name = SQObjectPtr(func_0013EB80(ss, funcz[i].name, -1), 0x08000010);
        if (funcz[i].typemask && !func_001458A0(&nc->_typecheck, funcz[i].typemask)) return 0;
        func_0014B7D0(t, SQObjectPtr(func_0013EB80(ss, funcz[i].name, -1), 0x08000010), SQObjectPtr(nc, 0x08000200));
        i++;
    }
    return t;
}
