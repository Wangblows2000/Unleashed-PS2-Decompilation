#include "common.h"
extern "C" void func_000DCC90(void* t, const char* s);
extern "C" void func_000D2760(void* t, s32 f);
struct UnkStr {
    u32 w0; char c[4]; u32 p;
    UnkStr(const char* s) { func_000DCC90(this, s); }
    ~UnkStr() { func_000D2760(this, -1); }
};
struct Self { char p0[0x184]; s32 m184; f32 m188; char p1[4]; f32 m190; char p2[0x508 - 0x194]; u8 m508; char p3[0x608 - 0x509]; s32 m608; };
extern "C" {
extern f32 D_008723D8;
extern char D_007FDFA8[], D_007FDFB0[], D_007FDFC0[], D_007FDF40[];
void func_0047AB90(Self* s, s32 a, const UnkStr& t);
void func_0047AAE0(Self* s, const UnkStr& t);
bool func_0047AB40(Self* s, const UnkStr& t);
void func_0047B8F0(Self* s);
void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
void func_0047AC40(Self* s, s32 a);
void func_0047AFB0(Self* s, s32 a);
s32 func_0047AC70(Self* s);
s32 func_0047B030(Self* s);
s32 func_0047B990(Self* s);
void func_0047B000(Self* s);
void func_004799B0(Self* s, s32 a);
}
extern "C" void func_00479350(Self* self) {
    switch (self->m184) {
    case 0:
        func_0047AB90(self, 0, UnkStr(D_007FDFA8));
        func_0047B8F0(self);
        self->m188 = 0.0f;
        self->m184++;
        func_002C5C30(0x1A04A9, 0x10, 1, 0);
        break;
    case 1:
        self->m188 += self->m190;
        if (D_008723D8 < self->m188) {
            func_0047AC40(self, 1);
            func_0047AFB0(self, 3);
            func_002C5C30(0x1B04A9, 0x10, 1, 0);
            self->m184++;
        }
        break;
    case 2:
        if (func_0047AC70(self) && func_0047B030(self) && func_0047B990(self)) {
            func_0047B000(self);
            func_0047AB90(self, 0, UnkStr(D_007FDFB0));
            func_0047AAE0(self, UnkStr(D_007FDFC0));
            self->m184++;
        }
        break;
    case 3:
        if (func_0047AB40(self, UnkStr(D_007FDFC0))) {
            func_0047AB90(self, 0, UnkStr(D_007FDF40));
            func_0047AFB0(self, 4);
            self->m184++;
        }
        break;
    case 4:
        if (func_0047B030(self)) {
            func_0047B000(self);
            func_004799B0(self, 3);
            self->m608++;
            if (self->m608 > 10) self->m608 = 10;
            if (self->m608 >= 2) self->m508 = 0;
        }
        break;
    }
}
