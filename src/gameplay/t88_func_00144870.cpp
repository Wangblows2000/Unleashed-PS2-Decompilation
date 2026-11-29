#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct WeakRef { char pad[0xC]; u32 _type; void* _val; };
struct SS { char pad[0x3C]; void* _gc_chain; };
class C_0084B1E0 {
public:
    virtual ~C_0084B1E0() {
        if (_weakref) {
            _weakref->_type = 0x01000001;
            _weakref->_val = 0;
        }
    }
    virtual void Release();
    u32 _uiRef;
    WeakRef* _weakref;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084B0A0;
extern "C" void func_00149EA0(void** chain, C_0084B0A0* o);
class C_0084B0A0 : public C_0084B1E0 {
public:
    virtual ~C_0084B0A0() {}
    C_0084B0A0* _next;
    C_0084B0A0* _prev;
    SS* _sharedstate;
};
class C_0084B1B0 : public C_0084B0A0 {
public:
    virtual ~C_0084B1B0() {}
    C_0084B1B0* _delegate;
    bool SetDelegate(C_0084B1B0* mt) {
        C_0084B1B0* temp = mt;
        while (temp) {
            if (temp->_delegate == this) return false;
            temp = temp->_delegate;
        }
        if (_delegate) {
            _delegate->_uiRef--;
            if (_delegate->_uiRef == 0) _delegate->Release();
            _delegate = 0;
        }
        _delegate = mt;
        return true;
    }
};
class C_0084B110 : public C_0084B1B0 {
public:
    virtual ~C_0084B110() {
        if (!(_uiRef & 0x80000000)) func_00149EA0(&_sharedstate->_gc_chain, this);
        SetDelegate(0);
    }
};
C_0084B110* g_t88_00144870(C_0084B110* p) { delete p; return p; }
