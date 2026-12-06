#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
class Cnt {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { ++use; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
class UnkObj_001B8F30 {
public:
    char pad[0x50];
};
extern "C" UnkObj_001B8F30* CSonicPosturePluginForwardAutoRunQuickStep_Construct(UnkObj_001B8F30* p);
extern "C" void CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstructB(void* pn, UnkObj_001B8F30* p);
extern "C" void func_000E9D30(void* pn, UnkObj_001B8F30* p, UnkObj_001B8F30* q);
struct SC {
    Cnt* pi;
    SC(UnkObj_001B8F30* p) { CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstructB(this, p); }
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
    SC& operator=(const SC& r) {
        Cnt* tmp = r.pi;
        if (tmp != pi) {
            if (tmp != 0) tmp->add_ref();
            if (pi != 0) pi->release();
            pi = tmp;
        }
        return *this;
    }
};
struct SP {
    UnkObj_001B8F30* px;
    SC pn;
    SP(UnkObj_001B8F30* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct SPV {
    void* px;
    SC pn;
};
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
extern "C" {
extern const char* D_00870F68;
extern const char* D_00870F6C;
extern const char* D_00870F70;
char* func_00164070(void* p);
f32 func_0016E3B0(void* o);
f32 func_0016E420(void* o);
s32 func_0016E260(void* o);
s32 func_001D8920(void* o);
s32 func_001856C0(void* o, s32 k);
void func_001856D0(void* o, s32 k);
SPV func_00163F10(void* self, f32 k, const Str& s);
void func_0016BDF0(void* p, SP sp);
void func_00483120(void* p, f32 k, u8 b);
void func_0016E590(void* o, const Str& s);
void* func_0016EB70(void* o);
void func_001F6110(void* p, f32 k, u8 b);
s32 func_001DB6B0(void* o, void* self);
void func_00176D90(void* self);
}
struct Self { char pad[0x91]; u8 b91; u8 b92; u8 b93; u8 b94; char pad95[3]; SP sp; };
extern "C" void CStateRunQuickStep_Update(Self* self) {
    char* o = func_00164070(self);
    f32 a = func_0016E3B0(o);
    f32 b = func_0016E420(o);
    if (func_0016E260(o) || (self->b94 && !func_001D8920(o))) {
        if (func_001856C0(o, 0x2B)) {
            self->b93 = 1;
            func_00163F10(self, 0.0f, Str(D_00870F6C));
            return;
        } else {
            func_00163F10(self, 0.0f, Str(D_00870F68));
            return;
        }
    }
    if (0.0f <= a && !self->b91) {
        if (self->b94) {
            UnkObj_001B8F30* p = (UnkObj_001B8F30*)func_000D6BD0(0x50);
            if (p) p = CSonicPosturePluginForwardAutoRunQuickStep_Construct(p);
            self->sp = SP(p);
            func_0016BDF0(*(void**)(o + 0xD0), self->sp);
            func_00483120(self->sp.px, (8.0f - a) / (60.0f * b), self->b92);
        } else {
            func_0016E590(o, Str(D_00870F70));
            func_001F6110(func_0016EB70(o), (8.0f - a) / (60.0f * b), self->b92);
        }
        self->b91 = 1;
        func_001856D0(o, 0xC);
    }
    if (a < 8.0f || func_001856C0(o, 0x2B) || !func_001DB6B0(o, self)) {
        func_00176D90(self);
    }
}
/* CStateRunQuickStep_Update was func_001B8F30 (address 0x001B8F30); evidence: analysis/naming/names.csv */
