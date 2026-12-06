// near miss: 52/78, s1/s2 swapped between vm param and size local
#include "common.h"
extern "C" s32 sq_getinstanceup(void* v, s32 idx, void* p, u32 tag);
extern "C" s32 sq_getinteger(void* v, s32 idx, s32* i);
extern "C" s32 sq_throwerror(void* v, const char* s);
extern "C" u8* func_0011C850(s32 n);
extern "C" void __dla__FPv_thunk_Forward(void* p);
extern "C" void* func_0067EB10(void* d, const void* s, s32 n);
extern "C" void* func_0067ECC8(void* d, s32 c, s32 n);
extern char D_007AC8F0[];

class Blob_00157D30 {
public:
    virtual void v0();
    s32 _size;
    s32 _allocated;
    s32 _ptr;
    u8* _buf;
    u8 _owns;
    bool Resize(s32 n) {
        if (!_owns) return false;
        if (n != _allocated) {
            u8* newbuf = func_0011C850(n);
            func_0067ECC8(newbuf, 0, n);
            if (_size > n)
                func_0067EB10(newbuf, _buf, n);
            else
                func_0067EB10(newbuf, _buf, _size);
            __dla__FPv_thunk_Forward(_buf);
            _buf = newbuf;
            _allocated = n;
            if (_size > _allocated) _size = _allocated;
            if (_ptr > _allocated) _ptr = _allocated;
        }
        return true;
    }
};

extern "C" s32 _blob_resize(void* v) {
    Blob_00157D30* self = 0;
    if (sq_getinstanceup(v, 1, &self, 0x80000002) < 0) return -1;
    s32 size;
    sq_getinteger(v, 2, &size);
    if (!self->Resize(size)) return sq_throwerror(v, D_007AC8F0);
    return 0;
}
/* _blob_resize was func_00157D30 (address 0x00157D30); evidence: analysis/naming/names.csv */
