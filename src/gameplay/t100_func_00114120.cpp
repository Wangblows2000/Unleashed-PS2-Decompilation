#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001FA490(void* d, const void* s);
class Mtx {
public:
    char b[0x40];
    Mtx() {}
    Mtx(const Mtx& o) { func_001FA490(this, &o); }
    Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; }
};
struct M { char b[0x40]; };
struct Self_00114120 {
    char pad[0x24];
    u32 f24;
    char m28[0x2C];
    char* f54;
    s32 f58;
    void* f5C;
    char pad60[0xC];
    char* f6C;
    void* f70;
    char pad74[0xAC];
    char m120[4];
};
extern "C" Mtx* func_000D9360();
extern "C" Mtx func_0031D5A0(char* e, void* a, void* b);
extern "C" Mtx func_0031D640(char* e, void* a, void* b, void* c);
extern "C" void func_000DBC90(void* a, s32 k, M* m, s32 z);
extern "C" void func_00527A30(M* m, void* a, s32 k, void* b, void* c);
extern "C" void func_00114360(char* e, s32 n, Mtx* a, Self_00114120* self, void* b, M* m);
extern "C" void func_00114120(Self_00114120* self) {
    Mtx a;
    M m110;
    C_0084A2C0 v;
    Mtx mC0(*func_000D9360());
    s32 i;
    if (self->f24 & 2) {
        for (i = 0; i < self->f58; i++) {
            s32 off = i * 0x90;
            a = (func_0031D5A0(self->f54 + off, self->f70, self->m120));
            s32 k = *(s32*)(self->f54 + off + 0x80);
            if (k >= 0) func_000DBC90(self->f70, k, &m110, 0);
            func_00114360(self->f54 + off, 1, &a, self, self->m28, &m110);
        }
    } else {
        for (i = 0; i < self->f58; i++) {
            s32 off = i * 0x90;
            a = (func_0031D640(self->f54 + off, self->f6C, self->f5C, self->m120));
            s32 k = *(s32*)(self->f54 + off + 0x80);
            if (k >= 0) func_00527A30(&m110, *(void**)(self->f6C + 4), k, self->f5C, self->m120);
            func_00114360(self->f54 + off, 1, &a, self, self->m28, &m110);
        }
    }
}
