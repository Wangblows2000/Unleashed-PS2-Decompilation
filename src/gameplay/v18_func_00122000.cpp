/*
 * func_00122000 -- SLUS_218.46, 0x00122000, 1780 bytes.
 * STRONG HYPOTHESIS: Squirrel SQClass::NewSlot(ss, key, val, bstatic).
 */
#include "common.h"
class UnkVirt_00122000 { public: virtual ~UnkVirt_00122000(); virtual void Release(); u32 _uiRef; };
union SQObjectValue {
    f32 fFloat;
    UnkVirt_00122000* pRefCounted;
    void* pUserPointer;
    s32 nInteger;
};
struct SQObject { u32 _type; SQObjectValue _unVal; };
struct SQObjectPtr : SQObject {
    SQObjectPtr() { _type = 0x01000001; _unVal.pUserPointer = 0; }
    SQObjectPtr(s32 i) { _type = 0x05000002; _unVal.nInteger = i; }
    ~SQObjectPtr() {
        if (_type & 0x08000000) {
            if (--_unVal.pRefCounted->_uiRef == 0) _unVal.pRefCounted->Release();
        }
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
struct SQClassMember {
    SQObjectPtr val;
    SQObjectPtr attrs;
};
extern "C" void* func_0010B540(u32 n, void* p);
extern "C" void func_00121250(SQClassMember* d, const SQClassMember* s);
struct SQClassMemberVec;
extern "C" void func_00121C40(SQClassMemberVec* v, u32 n);
inline void* operator new(unsigned int n, void* p) { return func_0010B540(n, p); }
struct CM_00122000 { char b[0x10]; CM_00122000(const SQClassMember& s) { func_00121250((SQClassMember*)this, &s); } };
struct SQClassMemberVec {
    SQClassMember* _vals;
    u32 _size;
    u32 _allocated;
    u32 size() const { return _size; }
    SQClassMember& operator[](u32 i) { return _vals[i]; }
    SQClassMember& push_back(const SQClassMember& v) {
        if (_allocated <= _size) func_00121C40(this, _size * 2);
        return *(SQClassMember*)(new ((void*)&_vals[_size++]) CM_00122000(v));
    }
};
struct SQObjVec { SQObjectPtr* _vals; u32 _size; u32 _allocated; SQObjectPtr& operator[](u32 i) { return _vals[i]; } };
struct SQTable;
extern "C" bool func_0014B650(SQTable* t, const SQObjectPtr& k, SQObjectPtr& v);
extern "C" bool func_0014B7D0(SQTable* t, const SQObjectPtr& k, const SQObjectPtr& v);
struct SQSharedState;
extern "C" s32 func_00149AA0(SQSharedState* ss, const SQObjectPtr& name);
struct SQClass {
    char p0[0x18];
    SQTable* _members;
    char p1C[4];
    SQClassMemberVec _defaultvalues;
    SQClassMemberVec _methods;
    SQObjVec _metamethods;
    char p44[0x10];
    bool _locked;
};
extern "C" bool func_00122000(SQClass* self, SQSharedState* ss, const SQObjectPtr& key, const SQObjectPtr& val, bool bstatic) {
    SQObjectPtr temp;
    if (self->_locked)
        return false;
    if (func_0014B650(self->_members, key, temp) && (temp._unVal.nInteger & 0x02000000)) {
        self->_defaultvalues[temp._unVal.nInteger & 0x00FFFFFF].val = val;
        return true;
    }
    if (val._type == 0x08000100 || val._type == 0x08000200 || bstatic) {
        s32 mmidx;
        if ((val._type == 0x08000100 || val._type == 0x08000200) &&
            (mmidx = func_00149AA0(ss, key)) != -1) {
            self->_metamethods[mmidx] = val;
        } else {
            if (temp._type == 0x01000001) {
                SQClassMember m;
                m.val = val;
                func_0014B7D0(self->_members, key, SQObjectPtr((s32)(0x01000000 | self->_methods.size())));
                self->_methods.push_back(m);
            } else {
                self->_methods[temp._unVal.nInteger & 0x00FFFFFF].val = val;
            }
        }
        return true;
    }
    SQClassMember m;
    m.val = val;
    func_0014B7D0(self->_members, key, SQObjectPtr((s32)(0x02000000 | self->_defaultvalues.size())));
    self->_defaultvalues.push_back(m);
    return true;
}
