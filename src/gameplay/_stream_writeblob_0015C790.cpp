#include "common.h"
class UnkVirt_0015C790 {
public:
    virtual void v0();
    virtual s32 Write(void* buf, s32 size);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual s32 IsValid();
};
extern "C" char D_007ACE00[];
extern "C" char D_007ACE20[];
extern "C" char D_007ACE80[];
extern "C" char D_007ACE58[];
extern "C" s32 sq_getinstanceup(void* v, s32 idx, void** p, void* tag);
extern "C" s32 sq_throwerror(void* v, const char* msg);
extern "C" s32 func_00158680(void* v, s32 idx, void** p);
extern "C" s32 func_001586D0(void* v, s32 idx);
extern "C" void func_00116CB0(void* v, s32 n);
extern "C" s32 _stream_writeblob(void* v) {
    void* data;
    s32 size;
    UnkVirt_0015C790* self = 0;
    if (sq_getinstanceup(v, 1, (void**)&self, (void*)0x80000000) < 0)
        return sq_throwerror(v, D_007ACE00);
    if (!self->IsValid())
        return sq_throwerror(v, D_007ACE20);
    if (func_00158680(v, 2, &data) < 0)
        return sq_throwerror(v, D_007ACE80);
    size = func_001586D0(v, 2);
    if (self->Write(data, size) != size)
        return sq_throwerror(v, D_007ACE58);
    func_00116CB0(v, size);
    return 1;
}
/* _stream_writeblob was func_0015C790 (address 0x0015C790); evidence: analysis/naming/names.csv */
