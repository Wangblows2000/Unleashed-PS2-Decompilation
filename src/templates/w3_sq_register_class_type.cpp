// Family template: Squirrel/SqPlus-style script class registration (STRONG HYPOTHESIS: SqPlus
// RegisterClassType<T>, written with explicit calls). top = gettop(v) (0x00119AD0); newClass default-constructed
// (@A4@); if CreateClass(v, newClass, ClassType<T>::type = func_@A0@, name, base) (@A7@) succeeds:
// CreateFunction(newClass, func_@A1@, D_@A2@, 0) (@A8@; its returned object is destroyed by @A6@), then a copy
// (@A5@) of newClass is passed to func_@A3@ and destroyed; settop(v, top) (0x00119AE0); the class object is
// copy-constructed into *ret and newClass destroyed; returns 0. Real names unknown (address-based).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKSQOBJECT
#define DEF_W3_UNKSQOBJECT
struct UnkSqObject { void* vt; u32 _type; void* _unVal; };
#endif
extern "C" {
s32 func_00119AD0(void* v);
void func_00119AE0(void* v, s32 top);
void func_@A0@();
void func_@A1@();
extern char D_@A2@[];
void func_@A3@(UnkSqObject* cls);
void func_@A4@(UnkSqObject* self);
void func_@A5@(UnkSqObject* self, UnkSqObject* src);
void func_@A6@(UnkSqObject* self, s32 flags);
s32 func_@A7@(void* v, UnkSqObject* cls, void* tag, const char* name, const char* base);
void func_@A8@(UnkSqObject* ret, UnkSqObject* cls, void* fn, const char* name, s32 flags);
}
extern "C" s32 func_@SELF@(UnkSqObject* ret, void* v, const char* name, const char* base) {
    s32 top = func_00119AD0(v);
    UnkSqObject newClass;
    func_@A4@(&newClass);
    if (func_@A7@(v, &newClass, (void*)func_@A0@, name, base)) {
        UnkSqObject f;
        func_@A8@(&f, &newClass, (void*)func_@A1@, D_@A2@, 0);
        func_@A6@(&f, -1);
        UnkSqObject c;
        func_@A5@(&c, &newClass);
        func_@A3@(&c);
        func_@A6@(&c, -1);
    }
    func_00119AE0(v, top);
    func_@A5@(ret, &newClass);
    func_@A6@(&newClass, -1);
    return 0;
}
