#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct WeakRef { char pad[0xC]; u32 _type; void* _val; };
struct SS { char pad[0x3C]; void* _gc_chain; };
class SQRefCounted {
public:
    virtual ~SQRefCounted() {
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
class SQCollectable;
extern "C" void func_00149EA0(void** chain, SQCollectable* o);
class SQCollectable : public SQRefCounted {
public:
    virtual ~SQCollectable() {}
    SQCollectable* _next;
    SQCollectable* _prev;
    SS* _sharedstate;
};
class SQDelegable : public SQCollectable {
public:
    virtual ~SQDelegable() {}
    SQDelegable* _delegate;
    bool SetDelegate(SQDelegable* mt) {
        SQDelegable* temp = mt;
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
class SQUserData : public SQDelegable {
public:
    virtual ~SQUserData() {
        if (!(_uiRef & 0x80000000)) func_00149EA0(&_sharedstate->_gc_chain, this);
        SetDelegate(0);
    }
};
SQUserData* g_t88_00144870(SQUserData* p) { delete p; return p; }
