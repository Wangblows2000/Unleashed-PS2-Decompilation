#include "common.h"
extern "C" s32 func_0065D770(const char* path, s32 mode);
extern "C" s32 func_0065DDB8(s32 fd, void* buf, u32 n);
extern "C" s32 func_0065DA00(s32 fd);
extern "C" void func_005343A0(void* self, void* hdr);
extern "C" u32 func_005344D0(void* self);
extern "C" void* func_0051F1D0(u32 n);
extern "C" void func_0051F1E0(void* p);
extern "C" s32 func_0051EEE0(void* self, void* buf, u16 a, u16 b, u32 c, u16 e, s32 f);
struct Desc {
    u32 flags;
    const char* path;
    u16 h8;
    u16 hA;
    u32 fC;
    u32 f10;
};
struct Self { u32 f0; u32 f4; char pad8[0x40 - 8]; u32 f40; u32 f44; u32 f48; u32 f4C; };
extern "C" s32 func_00108520(Self* self, Desc* d) {
    s32 r;
    if (!(d->flags & 0x100)) {
        s32 fd = func_0065D770(d->path, 1);
        if (fd < 0) return -1;
        char hdr[0x20];
        if (func_0065DDB8(fd, hdr, 0x20) < 0) {
            func_0065DA00(fd);
            return -1;
        }
        func_005343A0(self, hdr);
        u32 sz = func_005344D0(self);
        void* buf = func_0051F1D0(sz);
        if (func_0065DDB8(fd, buf, sz) < 0) {
            func_0051F1E0(buf);
            func_0065DA00(fd);
            return -1;
        }
        func_0065DA00(fd);
        u32 fl = d->flags;
        u16 a, b;
        if (fl & 0x200) {
            a = 0;
            b = 0;
        } else {
            a = d->h8;
            b = d->hA;
        }
        u32 c = (fl & 0x400) ? d->fC : self->f0;
        u32 e = (fl & 0x800) ? d->f10 : self->f4;
        r = func_0051EEE0(self, buf, a, b, c, e, 1);
    } else {
        self->f40 = d->fC;
        self->f44 = d->f10;
        self->f4C = 0;
    }
    return r;
}
