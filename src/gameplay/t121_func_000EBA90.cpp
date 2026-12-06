#include "common.h"
struct CD_000DB3D0 { char pad[0x10]; ~CD_000DB3D0(); };
struct B16 { char pad[0x10]; };
struct H { char p0[0x36]; u16 h36; };
extern "C" {
extern char D_0087F7B0[];
int func_000EBA80(char*);
void func_000E8D80(char*, int);
int func_000FD610(char*);
void CVector_Construct2(void*);
void func_000EBD50(void*);
void func_000ED0C0(char*, void*, void*);
void CVector_Construct(void*, void*);
int func_000E77C0(char*);
int func_00115F40(char*, void*, int);
int func_00115EE0(char*, int);
int func_0010D340(char*);
H* func_000EA5E0(char*);
int func_00115EA0(char*, int);
int func_000E7D50(char*);
int func_0010D470(char*);
void func_000F0D30(char*, int, int, int);
}
extern "C" void func_000EBA90(char* s) {
    if (!func_000EBA80(D_0087F7B0)) {
        func_000E8D80(s, 4);
        return;
    }
    {
        int c = *(int*)(s + 0x24);
        int half = c / 2;
        if (c % 2 == 0) {
            int target;
            if (half == 0) {
                CD_000DB3D0 a;
                CVector_Construct2(&a);
                B16 b;
                func_000EBD50(&b);
                func_000ED0C0(s, &a, &b);
                {
                    CD_000DB3D0 t;
                    CVector_Construct(&t, &a);
                    target = func_00115F40(s + 0x5B0, &t, func_000E77C0(D_0087F7B0));
                }
                if (target < 0) target = func_00115EE0(s + 0x5B0, func_000E77C0(D_0087F7B0));
            } else {
                int d = 1;
                if (func_0010D340(D_0087F7B0)) {
                    if (func_000EA5E0(D_0087F7B0)->h36 != 0 && *(int*)(s + 0x728) != 0) d = -1;
                }
                target = *(int*)(s + 0x728) + d;
            }
            for (;;) {
                int r = func_00115EA0(s + 0x5B0, target);
                if (r == 9) {
                    func_000E8D80(s, 4);
                    return;
                }
                if (func_000E7D50(D_0087F7B0) == 1 && func_0010D470(D_0087F7B0) == 0 && r != func_000E77C0(D_0087F7B0)) {
                    if (half == 0) {
                        if (r < func_000E77C0(D_0087F7B0)) target++;
                        else target--;
                        continue;
                    }
                    func_000E8D80(s, 4);
                    return;
                }
                func_000F0D30(s, half, target, 1);
                *(int*)(s + 0x24) += 1;
                return;
            }
        } else {
            if (func_000FD610(s + half * 0x34 + 0x6FC)) {
                if (half <= 0) *(int*)(s + 0x24) += 1;
                else func_000E8D80(s, 4);
            }
        }
    }
}
