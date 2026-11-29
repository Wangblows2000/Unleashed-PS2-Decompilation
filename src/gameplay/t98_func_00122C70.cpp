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
    SQObjectPtr() { _type = 0x01000001; _unVal.pRefCounted = 0; }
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
struct SQClassMember { SQObjectPtr val; SQObjectPtr attrs; };
struct SQClass {
    char pad[0x18];
    void* _members;
    char pad1C[4];
    SQClassMember* _defaultvalues;
    char pad24[8];
    SQClassMember* _methods;
};
extern "C" u32 func_0014B650(void* t, const SQObjectPtr& key, SQObjectPtr& val);
extern "C" u32 func_00122C70(SQClass* c, const SQObjectPtr& key, SQObjectPtr& outval) {
    SQObjectPtr idx;
    if (func_0014B650(c->_members, key, idx)) {
        outval = ((idx._unVal.nInteger & 0x02000000) ? c->_defaultvalues[idx._unVal.nInteger & 0x00FFFFFF].attrs
                                           : c->_methods[idx._unVal.nInteger & 0x00FFFFFF].attrs);
        return 1;
    }
    return 0;
}
