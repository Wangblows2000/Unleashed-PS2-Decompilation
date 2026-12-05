#include "common.h"
struct VB { virtual ~VB(); virtual void Release() = 0; };
struct RC : VB { u32 _uiRef; };
union OV { f32 f; RC* p; s32 i; char* c; };
#define ISRC(t) ((t) & 0x08000000)
struct OP {
    u32 type;
    OV u;
    OP() { type = 0x01000001; u.p = 0; }
    OP(char* t) {
        type = 0x0A000020;
        u.c = t;
        if (ISRC(type)) u.p->_uiRef++;
    }
    ~OP() {
        if (ISRC(type) && --u.p->_uiRef == 0) u.p->Release();
    }
    OP& operator=(const OP& o) {
        u32 ot = type;
        OV ov = u;
        u = o.u;
        type = o.type;
        if (ISRC(type)) u.p->_uiRef++;
        if (ISRC(ot) && --ov.p->_uiRef == 0) ov.p->Release();
        return *this;
    }
};
class CO_00118E10_001162C0 {
public:
    u32 type;
    OV u;
    CO_00118E10_001162C0();
    ~CO_00118E10_001162C0();
};
struct Tbl { char pad[0x18]; char* _delegate; };
struct Cls { char pad[0x18]; void* _members; };
struct Inst {
    char pad[0x1C];
    Cls* _class;
    char pad20[0x2C - 0x20];
    OP _values[1];
    bool Set(const OP& key, const OP& val);
};
struct Arr {
    char pad[0x18];
    OP* _vals;
    s32 _size;
    bool Set(s32 n, const OP& val) {
        if (n >= 0 && n < _size) {
            _vals[n] = val;
            return true;
        }
        return false;
    }
};
struct VM {
    char pad[0x18];
    OP* _stk;
    char pad1C[0x34 - 0x1C];
    s32 _stackbase;
    OP _roottable;
};
extern "C" {
bool func_0014BEF0(void* t, const OP* k, const OP* v);
s32 func_0014B650(void* t, const OP* k, void* out);
void func_00118C60(OP* d, const OP* s);
void func_001576B0(VM* vm, const OP* o);
s32 func_001572A0(VM* vm, void* d, s32 mt, s32 n, OP* r);
char* func_0014DF20(u32 t);
void func_00135B70(VM* vm, const char* f, ...);
extern char D_007AC5C0[];
extern char D_007AC5E0[];
}
inline bool Inst::Set(const OP& key, const OP& val) {
    CO_00118E10_001162C0 idx;
    if (func_0014B650(_class->_members, &key, &idx) && (idx.u.i & 0x02000000)) {
        func_00118C60(&_values[(u32)idx.u.i & 0x00FFFFFF], &val);
        return true;
    }
    return false;
}
extern "C" bool func_00155F60(VM* vm, const OP& self_, const OP& key_, const OP& val_, bool fetchroot) {
    const OP* self = &self_;
    const OP* key = &key_;
    const OP* val = &val_;
    switch (self->type) {
    case 0x0A000020:
        if (func_0014BEF0(self->u.c, key, val)) return true;
        if (((Tbl*)self->u.c)->_delegate) {
            if (func_00155F60(vm, OP(((Tbl*)self->u.c)->_delegate), *key, *val, false)) return true;
        }
    case 0x0A000080:
        if (((Tbl*)self->u.c)->_delegate) {
            OP t;
            func_001576B0(vm, self);
            func_001576B0(vm, key);
            func_001576B0(vm, val);
            if (func_001572A0(vm, self->u.c, 6, 3, &t)) return true;
        }
        break;
    case 0x0A008000: {
        if (((Inst*)self->u.c)->Set(*key, *val)) return true;
        OP t;
        func_001576B0(vm, self);
        func_001576B0(vm, key);
        func_001576B0(vm, val);
        if (func_001572A0(vm, self->u.c, 6, 3, &t)) return true;
    } break;
    case 0x08000040:
        if (!(key->type & 0x04000000)) {
            char* kn = func_0014DF20(key->type);
            char* sn = func_0014DF20(self->type);
            func_00135B70(vm, D_007AC5C0, sn, kn);
            return false;
        }
        return ((Arr*)self->u.c)->Set((key->type == 0x05000004) ? (s32)key->u.f : key->u.i, *val);
    default:
        func_00135B70(vm, D_007AC5E0, func_0014DF20(self->type));
        return false;
    }
    if (fetchroot) {
        OP* s0 = (OP*)((vm->_stackbase << 3) + (s32)vm->_stk);
        if (s0->u.p == self->u.p && self->type == s0->type) {
            return func_0014BEF0(vm->_roottable.u.c, key, val);
        }
    }
    return false;
}
