#include "common.h"
class UnkVirt_0021CD00 { public: virtual ~UnkVirt_0021CD00(); };
struct StrL { u32 cap; u32 size; char* data; };
struct StrS { u8 islong : 1; u8 size : 7; char data[11]; };
struct Str {
    union { StrL l; StrS s; };
    bool is_long() const { return s.islong; }
    void set_short_size(u32 n) { s.size = n; }
    void clear() {
        if (!(l.cap & 1)) { s.data[0] = 0; set_short_size(0); }
        else { *l.data = 0; l.size = 0; }
    }
};
struct Obj {
    UnkVirt_0021CD00* p;
    char pad4[8];
    Str name;
    void close() {
        if (p) { delete p; p = 0; }
        name.clear();
    }
    bool attach(UnkVirt_0021CD00* n) {
        if (!n) return false;
        if (p) close();
        p = n;
        return true;
    }
};
extern "C" UnkVirt_0021CD00* func_00222FE0(void* a, void* b);
extern "C" void BasicString_AssignCStr(Str* s, void* b);
extern "C" bool func_0021CD00(Obj* self, void* a, void* b) {
    UnkVirt_0021CD00* n = func_00222FE0(a, b);
    if (!n) return false;
    BasicString_AssignCStr(&self->name, b);
    return self->attach(n);
}
