#include "common.h"
struct Str2B9B20 { u32 f; char pad[4]; char* p; const char* c() const { return (f & 1) ? p : (const char*)this + 1; } };
struct In2B9B20 { char pad[0x10]; void* h; Str2B9B20 s; };
struct S2B9B20 { char pad[0x4C]; In2B9B20* in; };
extern "C" s32 func_00217A50(void* h, const char* s);
extern "C" s32 func_002B9B20(S2B9B20* s) {
    In2B9B20* in = s->in;
    if (in->h != 0) {
        const Str2B9B20& st = in->s;
        return func_00217A50(in->h, st.c());
    }
    return 1;
}
