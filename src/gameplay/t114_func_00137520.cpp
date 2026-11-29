#include "common.h"
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    virtual void Release();
    u32 _uiRef;
};
union SQObjectValue { SQRefCounted* pRefCounted; s32 nInteger; f32 fFloat; };
struct SQObject {
    u32 _type;
    SQObjectValue _unVal;
};
struct SQObjectPtr : SQObject {
    SQObjectPtr() { _type = 0x01000001; _unVal.nInteger = 0; }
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
    SQObjectPtr& operator=(const SQObject& obj) {
        u32 tOldType = _type;
        SQObjectValue unOldVal;
        unOldVal.nInteger = _unVal.nInteger;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & 0x08000000) && (--unOldVal.pRefCounted->_uiRef) == 0) unOldVal.pRefCounted->Release();
        return *this;
    }
};
inline void* operator new(unsigned int, void* p) { return p; }
struct SQLocalVarInfo {
    SQLocalVarInfo() : _start_op(0), _end_op(0) {}
    SQLocalVarInfo(const SQLocalVarInfo& lvi) {
        _name = lvi._name;
        _start_op = lvi._start_op;
        _end_op = lvi._end_op;
        _pos = lvi._pos;
    }
    SQObjectPtr _name;
    u32 _start_op;
    u32 _end_op;
    u32 _pos;
};
extern "C" void* func_0013EAE0(void* p, u32 oldsize, u32 size);
template <class T> struct sqvector {
    T* _vals;
    u32 _size;
    u32 _allocated;
    void push_back(const T& val) {
        if (_allocated <= _size) _realloc(_size * 2);
        new ((void*)&_vals[_size++]) T(val);
    }
    void _realloc(u32 newsize) {
        newsize = (newsize > 0) ? newsize : 4;
        _vals = (T*)func_0013EAE0(_vals, _allocated * sizeof(T), newsize * sizeof(T));
        _allocated = newsize;
    }
    u32 size() const { return _size; }
};
struct SQFuncState {
    char pad0[4];
    sqvector<SQLocalVarInfo> _vlocals;
    char pad10[0xC];
    u32 _stacksize;
    char pad20[0x40];
    sqvector<u32> _instructions;
    s32 GetCurrentPos() { return _instructions.size() - 1; }
};
extern "C" s32 func_00137520(SQFuncState* fs, const SQObject& name) {
    s32 pos = fs->_vlocals.size();
    SQLocalVarInfo lvi;
    lvi._name = name;
    lvi._start_op = fs->GetCurrentPos() + 1;
    lvi._pos = fs->_vlocals.size();
    fs->_vlocals.push_back(lvi);
    if (fs->_vlocals.size() > fs->_stacksize) fs->_stacksize = fs->_vlocals.size();
    return pos;
}
