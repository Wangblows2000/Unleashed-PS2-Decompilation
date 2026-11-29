#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890CD0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_002AF780(void*, int, void*, int, int);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890CD0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct R16 { char b[0x40]; };
class Sg {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual int v24();
};
extern "C" Sg* func_00164070();
extern "C" void func_0037E600(void*, int);
extern "C" void func_001FA490(R16*, int);
extern "C" C_0084A2C0 func_001F9D00(const R16&);
extern "C" C_0084A2C0 func_001F9CF0(const R16&);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9D70(R16*, const C_0084A2C0&);
extern "C" void func_002F37D0(void*);
extern "C" void func_00380570(void*, int, int);
extern "C" void func_00385D50(char* t) {
    Sg* s = func_00164070();
    char* sc = (char*)s;
    func_0037E600(s, 0);
    *(int*)(sc + 0xA38) = 1;
    *(int*)(sc + 0xC8) = 0;
    *(int*)(t + 0x60) = 0;
    *(int*)(t + 0x5C) = 0;
    *(f32*)(t + 0x64) = 0.5f;
    R16 q;
    func_001FA490(&q, s->v24());
    func_001F9D70(&q, func_000ED300(func_001F9D00(q), func_0016F6D0(1.0f, func_001F9CF0(q))));
    func_002AF780(getS(), 0x2D, &q, 0, 1);
    *(int*)(sc + 0xA28) = 0;
    *(int*)(sc + 0xA3C) = 0;
    *(int*)(sc + 0xB00) = 0;
    func_002F37D0(sc + 0xBB0);
    if (*(int*)(sc + 0xB24) != -1) {
        *(int*)(sc + 0xA34) = 0;
        func_00380570(s, 0x23FAE, 1);
    }
    func_00380570(s, 0x33FAE, 0);
}
