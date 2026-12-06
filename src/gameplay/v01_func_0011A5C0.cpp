#include "common.h"
struct Ent { u32 type; char* ptr; };
struct Val { u32 type; u32 bits; };
struct Tbl { char pad[0x18]; void* x18; Tbl* x1C; char pad20[0xC]; Ent arr[1]; };
struct Op { u32 type; Tbl* x4; };
extern "C" char D_007AACD0[];
extern "C" char D_007AACF0[];
extern "C" Op* func_00157790(void* self, s32 i);
extern "C" Val* func_00157770(void* self, s32 i);
extern "C" s32 func_0014B650(void* t, Val* a, Val* b);
extern "C" Ent* func_0011A920(void* arr, u32 idx);
extern "C" void func_0011A890(Val* v, Ent* e);
extern "C" void func_00118C60(Val* v, Ent* e);
extern "C" s32 func_00155790(void* self, Op* op, Val* a, Val* b, s32, s32);
extern "C" void func_001575E0(void* self, s32);
extern "C" s32 sq_throwerror(void* self, char* msg);
inline Ent* Resolve(Ent* e) {
    if (e->type != 0x08010000) return e;
    return (Ent*)(e->ptr + 0xC);
}
inline bool H2(Tbl* t, Val* a, Val* b) {
    if (func_0014B650(t->x18, a, b)) {
    u32 bits = b->bits;
    if (bits & 0x02000000) {
        func_0011A890(b, Resolve(func_0011A920((char*)t + 0x20, bits & 0xFFFFFF)));
    } else {
        func_00118C60(b, func_0011A920((char*)t + 0x2C, bits & 0xFFFFFF));
    }
    return true;
    }
    return false;
}
inline bool H3(Tbl* t, Val* a, Val* b) {
    if (func_0014B650(t->x1C->x18, a, b)) {
    u32 bits = b->bits;
    if (bits & 0x02000000) {
        func_0011A890(b, Resolve(&t->arr[bits & 0xFFFFFF]));
    } else {
        func_00118C60(b, func_0011A920((char*)t->x1C + 0x2C, bits & 0xFFFFFF));
    }
    return true;
    }
    return false;
}
extern "C" s32 sq_rawget(void* self, s32 idx) {
    Op* op;
    if (idx >= 0) op = func_00157790(self, idx + *(s32*)((char*)self + 0x34) - 1);
    else op = (Op*)func_00157770(self, idx);
    switch (op->type) {
    case 0x0A000020: {
        Val* a = func_00157770(self, -1);
        Val* b = func_00157770(self, -1);
        if (func_0014B650(op->x4, a, b)) return 0;
        goto err;
    }
    case 0x08004000:
        if (H2(op->x4, func_00157770(self, -1), func_00157770(self, -1))) return 0;
        goto err;
    case 0x0A008000:
        if (H3(op->x4, func_00157770(self, -1), func_00157770(self, -1))) return 0;
        goto err;
    case 0x08000040: {
        Val* a = func_00157770(self, -1);
        Val* b = func_00157770(self, -1);
        if (func_00155790(self, op, a, b, 0, 0)) return 0;
        goto err;
    }
    default:
        func_001575E0(self, 1);
        return sq_throwerror(self, D_007AACF0);
    }
err:
    func_001575E0(self, 1);
    return sq_throwerror(self, D_007AACD0);
}
/* sq_rawget was func_0011A5C0 (address 0x0011A5C0); evidence: analysis/naming/names.csv */
