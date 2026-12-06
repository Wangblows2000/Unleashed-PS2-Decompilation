#include "common.h"
struct StrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct Raw12 {
    u32 w[3];
};
struct Tag {
    Tag() {}
};
struct Str;
extern "C" Str* BasicString_ReplaceRange(Str* self, u32 pos, u32 n1, const char* first, const char* last, Tag tag);
extern "C" void BasicString_Reserve(Str* self, u32 n);
extern "C" void func_000D6BF0(void* p);
struct Str {
    union {
        StrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    Str() {
        u32* w = (u32*)this;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
    }
    Str(const Str& o) {
        if (!(o.w0 & 1)) {
            *(Raw12*)this = *(const Raw12*)&o;
        } else {
            u32* w = (u32*)this;
            for (u32 i = 0; i < 3; i++) w[i] = 0;
            BasicString_Reserve(this, o.size_);
            BasicString_ReplaceRange(this, 0, 0, o.data, o.data + o.size_, Tag());
        }
    }
    ~Str() { if (w0 & 1) func_000D6BF0(data); }
    u32 size() const {
        bool sh = !(w0 & 1);
        return sh ? s.size : size_;
    }
};
struct std_exception { virtual ~std_exception() {} };
struct boost_io_too_few_args : std_exception {
    s32 a;
    s32 b;
    boost_io_too_few_args(s32 x, s32 y) : a(x), b(y) {}
};
extern "C" void func_000D15C0(const std_exception& e);
struct Elem {
    s32 kind;
    Str a;
    Str b;
    s64 width;
    char pad28[8];
    s8 fill;
    char pad31[0x1F];
};
struct Obj {
    u32 pad0;
    u32 n;
    Elem* arr;
    char padC[0x10];
    s32 i1C;
    s32 i20;
    u8 done;
    Str s;
};
extern "C" u8 func_002CE750(Obj* o);
extern "C" u32 func_002CF310(Obj* o);
extern "C" void func_002CE840(Str* s, const Str* o);
extern "C" void func_002CE870(Str* s, u32 n, char c);
extern "C" Str func_002CDA70(Obj* o) {
    if (o->n == 0) return o->s;
    if (o->i1C < o->i20 && (func_002CE750(o) & 2)) {
        func_000D15C0(boost_io_too_few_args(o->i1C, o->i20));
    }
    Str t;
    BasicString_Reserve(&t, func_002CF310(o));
    func_002CE840(&t, &o->s);
    for (u64 i = 0; i < o->n; i++) {
        Elem* e = &o->arr[i];
        func_002CE840(&t, &e->a);
        if (e->kind == -2) {
            if (t.size() < (u32)e->width) func_002CE870(&t, (u32)e->width - t.size(), e->fill);
        }
        func_002CE840(&t, &e->b);
    }
    o->done = 1;
    return t;
}
