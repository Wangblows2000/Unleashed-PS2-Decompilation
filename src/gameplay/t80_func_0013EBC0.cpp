#include "common.h"
class RcBase13EBC0 { public: virtual void v0(); virtual void Release(); };
class UnkVirt_0013EBC0 : public RcBase13EBC0 { public: u32 uiRef; };
struct ObjPtr {
    u32 type;
    UnkVirt_0013EBC0* val;
    ObjPtr& operator=(s32 i) {
        if ((type & 0x08000000) && (--val->uiRef == 0)) val->Release();
        val = (UnkVirt_0013EBC0*)i;
        type = 0x05000002;
        return *this;
    }
};
struct Str13EBC0 { char pad[0x14]; s32 len; char pad18[4]; char val[1]; };
extern "C" s32 func_0013ECD0(const ObjPtr* p);
extern "C" s32 func_0013EBC0(Str13EBC0* s, const ObjPtr* refpos, ObjPtr* outkey, ObjPtr* outval) {
    s32 idx = func_0013ECD0(refpos);
    while (idx < s->len) {
        *outkey = idx;
        *outval = (s32)s->val[idx];
        return ++idx;
    }
    return -1;
}
