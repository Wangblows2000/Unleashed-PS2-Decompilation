#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
class UnkVirt_00137210 { public: virtual ~UnkVirt_00137210(); virtual void Release(); u32 _uiRef; };
union SQObjectValue { UnkVirt_00137210* pRefCounted; s32 nInteger; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = 0x01000001; _unVal.pRefCounted = 0; }
    ~SQObjectPtr() {
        if ((_type & 0x08000000) && --_unVal.pRefCounted->_uiRef == 0) _unVal.pRefCounted->Release();
    }
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType;
        SQObjectValue unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & 0x08000000) && --unOldVal.pRefCounted->_uiRef == 0) unOldVal.pRefCounted->Release();
        return *this;
    }
};
struct SQLocalVarInfo {
    SQObjectPtr _name;
    u32 _start_op;
    u32 _end_op;
    u32 _pos;
    SQLocalVarInfo() {}
    SQLocalVarInfo(const SQLocalVarInfo& lvi) {
        _name = lvi._name;
        _start_op = lvi._start_op;
        _end_op = lvi._end_op;
        _pos = lvi._pos;
    }
};
extern "C" void* func_0013EAE0(void* p, u32 oldsize, u32 size);
struct Vec {
    SQLocalVarInfo* _vals;
    u32 _size;
    u32 _allocated;
    SQLocalVarInfo& back() const { return _vals[_size - 1]; }
    void _realloc(u32 newsize) {
        newsize = (newsize > 0) ? newsize : 4;
        _vals = (SQLocalVarInfo*)func_0013EAE0(_vals, _allocated * sizeof(SQLocalVarInfo), newsize * sizeof(SQLocalVarInfo));
        _allocated = newsize;
    }
    void push_back(const SQLocalVarInfo& val) {
        if (_allocated <= _size) _realloc(_size * 2);
        new ((void*)&_vals[_size++]) SQLocalVarInfo(val);
    }
    void pop_back() {
        _size--;
        _vals[_size].~SQLocalVarInfo();
    }
};
struct SQFuncState {
    char p0[4];
    Vec _vlocals;
    char p10[0x54];
    u32 _instr_size;
    char p68[4];
    Vec _localvarinfos;
    s32 GetCurrentPos() { return _instr_size - 1; }
};
extern "C" void func_00137210(SQFuncState* fs, s32 n) {
    s32 size = fs->_vlocals._size;
    while (size > n) {
        size--;
        SQLocalVarInfo lvi = fs->_vlocals.back();
        if (lvi._name._type != 0x01000001) {
            lvi._end_op = fs->GetCurrentPos();
            fs->_localvarinfos.push_back(lvi);
        }
        fs->_vlocals.pop_back();
    }
}
