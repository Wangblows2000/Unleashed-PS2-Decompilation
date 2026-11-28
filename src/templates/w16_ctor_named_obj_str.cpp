// Family template: constructor-like initialiser of a 0x60-byte object (TENTATIVE; written as a plain function
// because the embedded polymorphic member's vtables D_@A0@ (base) / D_@A1@ cannot be named as a class here):
// nine words and a byte cleared, an MSL string at +0x28 (zeroed), byte +0x34 = 0xFF, member at +0x38 (vptr
// D_@A0@ then D_@A1@, seven words cleared, bytes +0x58 = 0, +0x59 = 0x18, +0x5C = 0); if name is non-null a
// temporary string is built from it (strlen-like func_@A2@, reserve-like func_@A3@, the w16 replace
// func_@A4@) and passed to func_@A5@(this, &tmp); the temporary's long buffer is then freed. Returns this.
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
struct W16FwdTag4 {
    W16FwdTag4() {}
};
struct W16NStr {
    u32 w0;
    u32 size;
    char* data;
    W16NStr() {
        u32* w = (u32*)this;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
    }
    ~W16NStr() {
        if (w0 & 1) operator delete(data);
    }
};
struct W16NamedObj {
    u32 w0[9];
    u8 b24;
    u8 pad25[3];
    u32 s28[3];
    u8 b34;
    u8 pad35[3];
    void* vt38;
    u32 w3C[6];
    u32 w54;
    u8 b58;
    u8 b59;
    u8 pad5A[2];
    u8 b5C;
};
extern "C" u8 D_@A0@[];
extern "C" u8 D_@A1@[];
extern "C" u32 func_@A2@(const char* s);
extern "C" void func_@A3@(W16NStr* s, u32 n);
extern "C" W16NStr* func_@A4@(W16NStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag4 tag);
extern "C" void func_@A5@(W16NamedObj* self, W16NStr* s);
extern "C" W16NamedObj* func_@SELF@(W16NamedObj* self, const char* name) {
    self->w0[0] = 0;
    self->w0[1] = 0;
    self->w0[2] = 0;
    self->w0[3] = 0;
    self->w0[4] = 0;
    self->w0[5] = 0;
    self->w0[6] = 0;
    self->w0[7] = 0;
    self->w0[8] = 0;
    self->b24 = 0;
    u32* w = self->s28;
    for (u32 i = 0; i < 3; i++) w[i] = 0;
    self->b34 = 0xFF;
    self->vt38 = D_@A0@;
    self->w3C[0] = 0;
    self->w3C[1] = 0;
    self->w3C[2] = 0;
    self->w3C[3] = 0;
    self->w3C[4] = 0;
    self->w3C[5] = 0;
    self->vt38 = D_@A1@;
    self->w54 = 0;
    self->b58 = 0;
    self->b59 = 0x18;
    self->b5C = 0;
    if (name) {
        W16NStr t;
        u32 n = func_@A2@(name);
        func_@A3@(&t, n);
        func_@A4@(&t, 0, 0, name, name + n, W16FwdTag4());
        func_@A5@(self, &t);
    }
    return self;
}
