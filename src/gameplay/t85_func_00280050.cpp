#include "common.h"
// Chunk-file scan (TENTATIVE): header tag must equal D_0087310C; walks n chunks starting at +offC,
// storing the payload of the D_00873110 chunk into *out, stopping at D_00873140; chunk sizes are
// byte-swapped when virtual slot 2 of func_0027F570() returns nonzero.
extern "C" u32 D_0087310C;
extern "C" u32 D_00873110;
extern "C" u32 D_00873140;
class UnkVirt_00280050 {
public:
    virtual void v0();
    virtual void v1();
    virtual s32 v2();
};
extern "C" UnkVirt_00280050* func_0027F570(void);
extern "C" void func_0028D3E0(char* a, char* b);
struct T85Chunk { u32 tag; s32 size; s32 off; };
struct T85Hdr { u32 tag; s32 pad4; s32 n; s32 offC; s32 pad10; s32 off14; };
extern "C" void func_00280050(char** out, T85Hdr* h) {
    if (!out) return;
    if (out) *out = 0;
    if (h->tag != D_0087310C) return;
    s32 i;
    s32 n = h->n;
    char* base = (char*)h + h->offC;
    T85Chunk* c = (T85Chunk*)base;
    func_0028D3E0(base, (char*)h + h->off14);
    for (i = 0; i < n; i++) {
        u32 t = c->tag;
        if (t == D_00873110) {
            if (out) *out = base + c->off;
        } else if (t == D_00873140) {
            break;
        }
        s32 sz;
        if (func_0027F570()->v2()) {
            s32 x = c->size;
            sz = ((x & 0xFF000000) >> 24) | ((x & 0xFF0000) >> 8) | ((x & 0xFF00) << 8) | ((x & 0xFF) << 24);
        } else {
            sz = c->size;
        }
        c = (T85Chunk*)(sz + (int)c + 8);
    }
}
