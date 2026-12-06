#include "common.h"
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    u32 _uiRef; void* _weakref;
    virtual void Release();
};
union SQObjectValue { SQRefCounted* pRefCounted; s32 nInteger; };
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
struct VM { u8 p0[0x34]; s32 _stackbase; };
struct SQArr { u8 p0[0x18]; SQObjectPtr* _vals; s32 _size; };
extern "C" {
extern char D_007AAAB0[];
extern char D_007AAA40[];
s32 func_00119AD0(VM*);
void func_00135B70(VM*, const char*, ...);
SQObjectPtr* func_00157790(VM*, s32);
SQObjectPtr* func_00157770(VM*, s32);
SQRefCounted* func_00135D70(VM*, const SQObjectPtr&);
const char* func_0014DF20(u32);
}
static inline bool GetTyped(VM* v, s32 idx, u32 type, SQObjectPtr** o) {
    *o = (idx >= 0) ? func_00157790(v, idx + v->_stackbase - 1) : func_00157770(v, idx);
    if ((*o)->_type != type) {
        SQObjectPtr oval(func_00135D70(v, **o), 0x08000010);
        func_00135B70(v, D_007AAA40, func_0014DF20(type), (char*)oval._unVal.pRefCounted + 0x1C);
        return false;
    }
    return true;
}
extern "C" s32 func_00117B20(VM* v, s32 idx) {
    if (func_00119AD0(v) < 1) {
        func_00135B70(v, D_007AAAB0);
        return -1;
    }
    SQObjectPtr* o = 0;
    if (!GetTyped(v, idx, 0x08000040, &o)) return -1;
    SQArr* arr = (SQArr*)o->_unVal.pRefCounted;
    if (arr->_size > 0) {
        SQObjectPtr t;
        s32 size = arr->_size;
        s32 n = size >> 1;
        size -= 1;
        for (s32 i = 0; i < n; i++) {
            t = arr->_vals[i];

            arr->_vals[i] = arr->_vals[size - i];
            arr->_vals[size - i] = t;
        }
        return 0;
    }
    return 0;
}
