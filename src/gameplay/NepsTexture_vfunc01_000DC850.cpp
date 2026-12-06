#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    char* unk8;
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct B { u8 f : 1; u8 n : 7; };
class UnkVirt_000DC850 {
public:
    char pad[0x18];
    virtual void v0();
    virtual void v1();
    virtual void v2(const char* name, void* buf, u32 sz);
};
extern "C" char D_007A6A50[];
extern "C" char D_007A6A58[];
extern "C" char D_007A6A60[];
extern "C" void func_000DCD50(Str* s, u32 pos, u32 n, const char* a);
extern "C" u32 func_000DCDC0(Str* s, const char* a, u32 pos);
extern "C" void* func_000E3FD0(const char* name, s32 m);
extern "C" u32 func_000E4140(void* f);
extern "C" void* Heap_Alloc(u32 n, s32 a, s32 b, s32 c);
extern "C" u32 func_000E40A0(void* buf, void* f, u32 n);
extern "C" void func_000D6700(void* p);
extern "C" void func_000E4060(void* f);
static inline void del(void* p) { if (p) func_000D6700(p); }
static inline u32 size(Str* s) {
    u32 n;
    if (s->unk0 & 1) n = s->unk4;
    else n = ((B*)s)->n;
    return n;
}
static inline const char* c_str(Str* s) {
    if (s->unk0 & 1) return s->unk8;
    return (const char*)s + 1;
}
extern "C" void NepsTexture_vfunc01(UnkVirt_000DC850* self, const char* name) {
    Str s(name);
    func_000DCD50(&s, size(&s) - 3, 3, D_007A6A50);
    for (unsigned long pos = func_000DCDC0(&s, D_007A6A58, 0); pos != (unsigned long)-1; pos = func_000DCDC0(&s, D_007A6A58, pos)) {
        func_000DCD50(&s, pos, 1, D_007A6A60);
    }
    void* f = func_000E3FD0(c_str(&s), 1);
    if (f) {
        u32 sz = func_000E4140(f);
        void* buf = Heap_Alloc(sz, 0, 0, 0);
        if (buf) {
            if (sz != func_000E40A0(buf, f, sz)) {
                del(buf);
                buf = 0;
            } else {
                self->v2(name, buf, sz);
            }
            if (buf) del(buf);
        }
        func_000E4060(f);
    }
}
/* NepsTexture_vfunc01 was func_000DC850 (address 0x000DC850); evidence: analysis/naming/names.csv */
