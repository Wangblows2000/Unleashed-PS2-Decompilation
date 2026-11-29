#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; };
struct It { void* p; It(void* q) : p(q) {} It(const It&); };
struct Node { Node* prev; Node* next; };
struct List;
extern "C" {
void func_00109CA0(List* l);
It func_00109B10(List* l, It first, It last);
}
struct List {
    s32 size;
    Node hdr;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, It(hdr.next), It(&hdr)); }
};
class C_0084A630 { public: s32 f0; char pad4[8]; C_0084A630() : f0(0) {} virtual ~C_0084A630() {} };
class C_00852A58 : public C_0084A630 { public: s32* pc; C_00852A58(s32* c) : pc(c) {} virtual ~C_00852A58() {} };
class UnkVirt_0032E250 { public: char pad[0x1C]; virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(C_00852A58* v); };
struct G { char pad[0xD0]; C_0084A2C0 vD0; C_0084A2C0 vE0; };
extern "C" {
void* func_00109540(void* p, int n);
void func_001FD0F0(void* p, List* l, int n);
UnkVirt_0032E250* func_001ED790(void* p, int a, int b);
M func_001F9E20(void* p);
C_0084A2C0 func_001DA790(const M& m, const C_0084A2C0& v);
C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
}
extern G* D_00872F48;
extern "C" s32 func_0032E250(char* self, s32 n) {
    {
        List l;
        func_001FD0F0(func_00109540(self, 0), &l, 0);
        if (l.size == 0) {
            if (*(u8*)(self + 0x220)) {
                *(u8*)(self + 0x220) = 0;
                goto done;
            }
            return 0;
        }
        *(u8*)(self + 0x220) = 1;
    }
done:
    UnkVirt_0032E250* e2 = func_001ED790(D_00872F48, 0, 0);
    s32 count = 0;
    {
        C_00852A58 cb(&count);
        e2->vf48(&cb);
        if (count < n) return 0;
    }
    C_0084A2C0 a(D_00872F48->vE0);
    C_0084A2C0 b(D_00872F48->vD0);
    func_000DB420(a, func_001DA790(func_001F9E20(self + 0xC0), a));
    func_000DB420(b, func_001DA790(func_001F9E20(self + 0xC0), b));
    if (a.z < *(f32*)(self + 0x208)) return 0;
    if (b.z > *(f32*)(self + 0x208)) return 0;
    return 1;
}
