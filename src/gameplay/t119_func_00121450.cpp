#include "common.h"
#define OT_NULL 0x01000001
#define SQOBJECT_REF_COUNTED 0x08000000
class SQRefBase { public: virtual ~SQRefBase(); virtual void Release(); };
class SQRefCounted : public SQRefBase { public: u32 _uiRef; };
union SQObjectValue { SQRefCounted* pRefCounted; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = OT_NULL; _unVal.pRefCounted = 0; }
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
struct SQClassMember {
    SQObjectPtr val;
    SQObjectPtr attrs;
    SQClassMember() {}
    SQClassMember(const SQClassMember& o) { val = o.val; attrs = o.attrs; }
};
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void* func_0013EAE0(void* p, u32 oldsize, u32 newsize);
struct Vec { SQClassMember* _vals; u32 _size; u32 _allocated; };
extern "C" void func_00121450(Vec* v, u32 newsize, const SQClassMember& fill) {
    if (newsize > v->_allocated) {
        u32 n = (newsize > 0) ? newsize : 4;
        v->_vals = (SQClassMember*)func_0013EAE0(v->_vals, v->_allocated * sizeof(SQClassMember), n * sizeof(SQClassMember));
        v->_allocated = n;
    }
    if (newsize > v->_size) {
        while (v->_size < newsize) {
            new ((void*)&v->_vals[v->_size]) SQClassMember(fill);
            v->_size++;
        }
    } else {
        for (u32 i = newsize; i < v->_size; i++) {
            v->_vals[i].~SQClassMember();
        }
        v->_size = newsize;
    }
}
