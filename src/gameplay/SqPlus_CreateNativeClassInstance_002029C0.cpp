#include "common.h"
struct HO { u32 t; void* p; };
extern "C" void SquirrelObject_ConstructFromHandle(void* d, HO h);
extern "C" void func_001F5B10(void* d);
extern "C" void SquirrelObject_Destruct(void* d, int f);
struct CD {
    u32 m0; HO o; u32 mC;
    CD(const HO& h) { SquirrelObject_ConstructFromHandle(this, h); }
    CD() { func_001F5B10(this); }
    CD(const CD&);
    ~CD() { SquirrelObject_Destruct(this, -1); }
};
extern "C" char D_007C3370[];
extern "C" char D_007C3378[];
extern "C" void func_00202BF0();
extern "C" s32 func_00119AD0(void* v);
extern "C" void func_00118F20(void* v);
extern "C" void sq_pushstring(void* v, const char* s, int n);
extern "C" s32 sq_rawget(void* v, int i);
extern "C" s32 sq_createinstance(void* v, int i);
extern "C" void sq_settop(void* v, s32 top);
extern "C" void func_0011A930(void* v, int i, HO* o);
extern "C" void SqObject_RawSetIntUserPointer(CD* c, void* f, void* name);
extern "C" void SqObject_RawSetStringObject(CD* c, char* key, CD* val);
extern "C" CD func_001F5340(CD* c, char* key);
extern "C" s32 SqObject_GetSize(CD* c);
extern "C" CD SquirrelObject_GetValueInt(CD* c, int i);
extern "C" void sq_pushobject(void* v, HO o);
extern "C" void sq_gettypetag(void* v, int i, s32* r);
extern "C" void func_00119B70(void* v);
extern "C" void func_00119B80(void* v, int n);
extern "C" s32 sq_setinstanceup(void* v, int i, void* name);
extern "C" void sq_setreleasehook(void* v, int i, void* p);
extern "C" bool SqPlus_CreateNativeClassInstance(void* v, const char* cls, void* name, void* p) {
    s32 r;
    HO obj;
    s32 top = func_00119AD0(v);
    func_00118F20(v);
    sq_pushstring(v, cls, -1);
    if (sq_rawget(v, -2) < 0) {
        sq_settop(v, top);
        return false;
    }
    if (sq_createinstance(v, -1) < 0) {
        sq_settop(v, top);
        return false;
    }
    func_0011A930(v, -1, &obj);
    CD a(obj);
    {
        CD b;
        SqObject_RawSetIntUserPointer(&b, (void*)func_00202BF0, name);
        SqObject_RawSetStringObject(&a, D_007C3378, &b);
        CD c = func_001F5340(&a, D_007C3370);
        s32 n = SqObject_GetSize(&c);
        if (n > 1) for (int i = 0; i < n - 1; i++) {
            CD d = SquirrelObject_GetValueInt(&c, i);
            sq_pushobject(v, d.o);
            sq_gettypetag(v, -1, &r);
            SqObject_RawSetIntUserPointer(&b, (void*)r, name);
            func_00119B70(v);
        }
    }
    func_00119B80(v, -3);
    func_00119B80(v, -2);
    if (sq_setinstanceup(v, -1, name) < 0) {
        sq_settop(v, top);
        return false;
    }
    sq_setreleasehook(v, -1, p);
    return true;
}
/* SqPlus_CreateNativeClassInstance was func_002029C0 (address 0x002029C0); evidence: analysis/naming/names.csv */
