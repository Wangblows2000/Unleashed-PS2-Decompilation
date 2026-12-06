#include "common.h"
#define OT_NULL 0x01000001
#define OT_TABLE 0x0A000020
#define OT_CLASS 0x08004000
#define OT_STRING 0x08000010
#define SQOBJECT_REF_COUNTED 0x08000000
class SQRefBase { public: virtual ~SQRefBase(); virtual void Release(); };
class SQRefCounted : public SQRefBase { public: u32 _uiRef; };
struct SQString : SQRefCounted { char p[0x1C - 8]; char _val[1]; };
struct SQTable : SQRefCounted { char p[0x18 - 8]; void* _delegate; };
struct SQClass : SQRefCounted { char p[0x54 - 8]; u8 _locked; };
union SQObjectValue { SQRefCounted* pRefCounted; SQTable* pTable; SQClass* pClass; SQString* pString; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = OT_NULL; _unVal.pRefCounted = 0; }
    SQObjectPtr(SQString* x) { _type = OT_STRING; _unVal.pString = x; if (_type & SQOBJECT_REF_COUNTED) _unVal.pRefCounted->_uiRef++; }
    ~SQObjectPtr() {
        if ((_type & SQOBJECT_REF_COUNTED) && (--_unVal.pRefCounted->_uiRef == 0)) _unVal.pRefCounted->Release();
    }
};
struct SQVM { char p[0x80]; void* _sharedstate; };
extern "C" {
extern char D_007AC600[], D_007AC620[], D_007AC660[], D_007AC5C0[];
void func_00135B70(SQVM* v, const char* fmt, ...);
s32 func_0014B650(SQTable* t, const SQObjectPtr& key, SQObjectPtr& res);
void SQVM_Push(SQVM* v, const SQObjectPtr& o);
s32 func_001572A0(SQVM* v, SQTable* t, s32 mm, s32 n, SQObjectPtr& res);
void func_0014B7D0(SQTable* t, const SQObjectPtr& key, const SQObjectPtr& val);
s32 func_00122000(SQClass* c, void* ss, const SQObjectPtr& key, const SQObjectPtr& val, bool bstatic);
SQString* func_00135D70(SQVM* v, const SQObjectPtr& o);
const char* func_0014DF20(u32 type);
}
extern "C" bool SQVM_NewSlot(SQVM* v, const SQObjectPtr& self, const SQObjectPtr& key, const SQObjectPtr& val, bool bstatic) {
    if (key._type == OT_NULL) {
        func_00135B70(v, D_007AC600);
        return false;
    }
    switch (self._type) {
    case OT_TABLE: {
        bool rawcall = true;
        if (self._unVal.pTable->_delegate) {
            SQObjectPtr res;
            if (!func_0014B650(self._unVal.pTable, key, res)) {
                SQVM_Push(v, self);
                SQVM_Push(v, key);
                SQVM_Push(v, val);
                rawcall = !func_001572A0(v, self._unVal.pTable, 0xD, 3, res);
            }
        }
        if (rawcall) func_0014B7D0(self._unVal.pTable, key, val);
        break;
    }
    case OT_CLASS:
        if (!func_00122000(self._unVal.pClass, v->_sharedstate, key, val, bstatic)) {
            if (self._unVal.pClass->_locked) {
                func_00135B70(v, D_007AC620);
                return false;
            } else {
                SQObjectPtr oval = func_00135D70(v, key);
                func_00135B70(v, D_007AC660, oval._unVal.pString->_val);
                return false;
            }
        }
        break;
    default:
        {
            const char* kn = func_0014DF20(key._type);
            func_00135B70(v, D_007AC5C0, func_0014DF20(self._type), kn);
        }
        return false;
    }
    return true;
}
/* SQVM_NewSlot was func_00156B10 (address 0x00156B10); evidence: analysis/naming/names.csv */
