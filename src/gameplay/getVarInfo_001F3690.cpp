/*
 * getVarInfo -- SLUS_218.46, 0x001F3690, 320 bytes.
 * SqPlus-style getVarInfo(StackHandler&, VarRefPtr&): wraps stack object 1 in a SquirrelObject, builds the
 * name tag "_v" + string at stack index 2 (at most 255 chars) in a 258-byte ScriptStringVar buffer, and
 * looks it up with func_001F4F90 (raw user-data get). On failure returns
 * sq_throwerror(vm, "getVarInfo: Could not retrieve UserData"); on success stores the pointer and returns 0.
 * STRONG HYPOTHESIS (shape matches SqPlus); local type names are placeholders.
 */
#include "common.h"

union SqVal { void* p; int i; f32 f; };
struct HSqObj { int type; SqVal val; };
struct SqObj;
struct StackHandler { int top; void* vm; };

struct StrVar256 {
    u8 maxLength;
    char s[1];
    char ps[256];
    StrVar256() : maxLength(256) { s[0] = 0; }
};

extern "C" char D_007BFA60[];
extern "C" void func_0011AB60(HSqObj* o);
extern "C" void func_0011A930(void* vm, int idx, HSqObj* o);
extern "C" void sq_getstring(void* vm, int idx, const char** s);
extern "C" int sq_throwerror(void* vm, const char* err);
extern "C" void SquirrelObject_ConstructFromHandle(SqObj* s, HSqObj h);
extern "C" void SquirrelObject_Destruct(void* s, int f);
struct SqObj { char b[12]; };
extern "C" int func_001F4F90(SqObj* s, const char* key, void** data, void* tag);

static inline HSqObj getObjectHandle(StackHandler* sa, int idx) {
    HSqObj x;
    if (idx > 0 && idx <= sa->top) {
        func_0011AB60(&x);
        func_0011A930(sa->vm, idx, &x);
    }
    return x;
}

static inline const char* getString(StackHandler* sa, int idx) {
    const char* x = 0;
    if (idx > 0 && idx <= sa->top) {
        sq_getstring(sa->vm, idx, &x);
    }
    return x;
}

static inline void getVarNameTag(char* buff, int maxSize, const char* scriptName) {
    char* d = buff;
    d[0] = '_';
    d[1] = 'v';
    d = &d[2];
    maxSize -= (2 + 1);
    int pos = 0;
    while (scriptName[pos] && pos < maxSize) {
        d[pos] = scriptName[pos];
        pos++;
    }
    d[pos] = 0;
}

extern "C" int getVarInfo(StackHandler* sa, void** vr) {
    void* data;
    const char* el;
    SqObj table;
    HSqObj u;
    HSqObj t;
    if (sa->top > 0) {
        func_0011AB60(&t);
        func_0011A930(sa->vm, 1, &t);
    }
    int tb = ((volatile int*)&t)[1];
    int ta = ((volatile int*)&t)[0];
    ((volatile int*)&u)[1] = tb;
    ((volatile int*)&u)[0] = ta;
    SquirrelObject_ConstructFromHandle(&table, u);
    el = getString(sa, 2);
    StrVar256 varNameTag;
    char* key = varNameTag.s;
    getVarNameTag(key, sizeof(varNameTag), el);
    data = 0;
    if (!func_001F4F90(&table, key, &data, 0)) {
        int r = sq_throwerror(sa->vm, D_007BFA60);
        SquirrelObject_Destruct(&table, -1);
        return r;
    }
    *vr = data;
    SquirrelObject_Destruct(&table, -1);
    return 0;
}
/* getVarInfo was func_001F3690 (address 0x001F3690); evidence: analysis/naming/names.csv */
