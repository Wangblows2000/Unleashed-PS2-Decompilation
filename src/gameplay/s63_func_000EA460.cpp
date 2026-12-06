#include "common.h"
struct S { char p[0x6F8]; void* f6f8; };
extern "C" {
extern char D_0087F7B0[];
extern char D_007A7270[];
extern char D_0087C320[];
void* func_000FDA10(void*, int);
void func_000FE1A0(void*, void*);
void func_000FD0C0(void*, int);
int func_0010D340(char*);
u16* func_000EA5E0(char*);
void func_00681230(void*, char*, int);
void* func_000FE040(void*, void*);
void* func_001F7740();
void func_001F7830(void*, void*);
void* func_000E6890(char*);
void func_000DD5C0(void*);
void func_000DD520(void*);
void* func_000EA5D0(void*);
int func_000EA5C0(void*);
void func_002913F0(void*, void*);
void CObjNutsBattle_CreateSingleton(void*);
void func_000EA460(S* s, void* a) {
    char t1[0x30];
    char buf[0x20];
    char t2[0x30];
    func_000FE1A0(t1, func_000FDA10(a, 1));
    void* r = 0;
    if (func_0010D340(D_0087F7B0)) {
        func_00681230(buf, D_007A7270, *func_000EA5E0(D_0087F7B0));
        r = func_000FE040(t1, buf);
    }
    void* x = func_001F7740();
    func_001F7830(x, func_000FDA10(t1, (int)r));
    func_000FD0C0(t1, -1);
    func_000DD5C0(func_000E6890(D_0087C320));
    func_000DD520(func_000FDA10(a, 2));
    func_002913F0(s->f6f8, func_000EA5D0(func_000FDA10(func_000FDA10(a, 3), 0)));
    func_000FE1A0(t2, func_000FDA10(a, 5));
    if (func_000EA5C0(t2) > 0x80) CObjNutsBattle_CreateSingleton(func_000EA5D0(t2));
    func_000FD0C0(t2, -1);
}
}
