#include "common.h"
extern "C" void func_00681230(char*, const char*, const char*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_00681AF0(const char*);
extern "C" s32 func_001F5230(void*, char*);
class CD_SquirrelObject { public: CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); char pad[0xC]; };
extern "C" CD_SquirrelObject func_001F5340(void*, char*);
extern "C" s32 SqObject_GetSize(const CD_SquirrelObject&);
extern "C" void* func_000D6BE0(unsigned int);
extern "C" char* func_00539830(void*, void*, void*, s32, s32);
extern "C" void CVector_Construct65();
extern "C" void CVector_Destruct75();
struct S38;
extern "C" f32 func_002A37F0(S38*, void*, char*, s32, const char*, f32);
extern "C" f32 ScriptTable_GetNestedFloat(S38*, void*, char*, s32, const char*, const char*, f32);
extern "C" s32 func_002A46F0(S38*, void*, char*, s32, const char*, s32);
extern "C" s32 ScriptTable_GetBoolAtIdxKey(S38*, void*, char*, s32, const char*, s32);
extern "C" char* func_002A5690(S38*, void*, char*, s32, const char*, const char*);
extern "C" char D_007EE460[];
extern "C" char D_007EE470[];
extern "C" char D_007EE478[];
extern "C" char D_007EE480[];
extern "C" char D_007EE488[];
extern "C" char D_007EE498[];
extern "C" char D_007EE4A0[];
extern "C" char D_007EE4B0[];
extern "C" char D_007EE4B8[];
extern "C" char D_007EE4C0[];
extern "C" char D_007EE4C8[];
extern "C" char D_007EE4D8[];
extern "C" char D_007EE4E0[];
extern "C" char D_007EE4E8[];
extern "C" char D_007EE4F0[];
extern "C" char D_007EE4F8[];
extern "C" char D_007EE508[];
extern "C" char D_007EE510[];
extern "C" char D_007EE518[];
extern "C" char D_007EE520[];
extern "C" char D_007EE528[];
extern "C" char D_007EE530[];
extern "C" char D_007EE538[];
extern "C" char D_007EE540[];
extern "C" char D_007EE548[];
extern "C" char D_007EE550[];
extern "C" char D_007EE558[];
extern "C" char D_007EE560[];
extern "C" char D_007EE568[];
extern "C" char D_007EE578[];
extern "C" char D_007EE580[];
extern "C" char D_007EE588[];
extern "C" char D_007EE590[];
extern "C" char D_007EE5A0[];
extern "C" char D_007EE5A8[];
extern "C" char D_007EE5B0[];
extern "C" char D_007EE5B8[];
extern "C" char D_007EE5C8[];
extern "C" char D_007EE5D8[];
extern "C" char D_007EE5E0[];
extern "C" char D_007EE5F0[];
extern "C" char D_007EE600[];
extern "C" char D_007EE608[];
extern "C" char D_007EE610[];
extern "C" char D_007EE618[];
extern "C" char D_007EE620[];
extern "C" char D_007EE628[];
extern "C" char D_007EE630[];
extern "C" char D_007EE638[];
extern "C" char D_007EE640[];
extern "C" char D_007EE648[];
extern "C" char D_007EE658[];
extern "C" char D_007EE660[];
extern "C" char D_007EE668[];
extern "C" char D_007EE678[];
extern "C" char D_007EE688[];
extern "C" char D_007EE690[];
extern "C" char D_007EE698[];
extern "C" char D_007EE6A0[];
extern "C" char D_007EE6A8[];
extern "C" char D_007EE6B0[];
extern "C" char D_007EE6B8[];
extern "C" char D_007EE6C8[];
extern "C" char D_007EE6D0[];
extern "C" char D_007EE6E0[];
extern "C" char D_007EE6F0[];
extern "C" char D_007EE6F8[];
extern "C" char D_007EE708[];
extern "C" char D_007EE718[];
extern "C" char D_007EE720[];
extern "C" char D_007EE730[];
extern "C" char D_007EE740[];
extern "C" char D_007EE748[];
extern "C" char D_007EE750[];
extern "C" char D_007EE758[];
extern "C" char D_007EE768[];
extern "C" char D_007EE770[];
extern "C" char D_007EE780[];
extern "C" char D_007EE798[];
extern "C" char D_007EE7A8[];
extern "C" char D_007EE7B0[];
extern "C" char D_007EE7C0[];
extern "C" char D_007EE7C8[];
extern "C" char D_007EE7D0[];
extern "C" char D_007EE7E0[];
extern "C" char D_007EE7F0[];
extern "C" char D_007EE7F8[];
struct S38 { char pad[0xC]; char* arr; s32 n; char* name; };
#define E (s->arr + i * 0x60)
#define F(T, off) (*(T*)(E + (off)))
extern "C" void CNutsScenario_vfunc00(S38* s, void* node) {
    char name[0x40];
    s32 i;
    char* type;
    func_00681230(name, D_007EE460, s->name);
    if (!func_001F5230(node, name)) return;
    s->n = SqObject_GetSize(func_001F5340(node, name));
    s32 cnt = s->n + 1;
    s->arr = func_00539830(func_000D6BE0(cnt * 0x60 + 0x10), (void*)CVector_Construct65, (void*)CVector_Destruct75, 0x60, cnt);
    for (i = 0; i < s->n; i++) {
        F(f32, 0x0) = func_002A37F0(s, node, name, i, D_007EE470, 0.0f);
        type = func_002A5690(s, node, name, i, D_007EE478, D_007EE480);
        if (func_00681890(type, D_007EE488) == 0) {
    F(s32, 0x4) = 0;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE4A0, D_007EE480));
    {
        s32 len = func_00681AF0(E + 16);
        if ((E + len)[0xD] == 'g' && (E + len)[0xE] == 'n' && (E + len)[0xF] == 'd') {
            (E + len)[0xD] = 's';
            (E + len)[0xE] = 'n';
            (E + len)[0xF] = 'd';
        }
    }
    F(s32, 0x30) = func_002A46F0(s, node, name, i, D_007EE4B0, 0);
    F(s32, 0x34) = func_002A46F0(s, node, name, i, D_007EE4B8, 0);
    F(f32, 0x38) = func_002A37F0(s, node, name, i, D_007EE4C0, 1.0f);
    F(f32, 0x40) = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4D8, 0.0f);
    F(f32, 0x44) = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4E0, 0.0f);
    F(f32, 0x48) = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4E8, 0.0f);
    F(s32, 0x50) = (s32)(func_002A37F0(s, node, name, i, D_007EE4F0, 0.0f) * 65536.0f / 360.0f);
    F(s32, 0x54) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE4F8, 0);
  } else if (func_00681890(type, D_007EE508) == 0) {
    F(s32, 0x4) = 1;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    func_00681230((E + 24), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
    F(f32, 0x14) = func_002A37F0(s, node, name, i, D_007EE520, 0.0f);
  } else if (func_00681890(type, D_007EE528) == 0) {
    F(s32, 0x4) = 2;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE510, D_007EE480));
    func_00681230((E + 48), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
  } else if (func_00681890(type, D_007EE530) == 0) {
    F(s32, 0x4) = 3;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE538, 0);
  } else if (func_00681890(type, D_007EE470) == 0) {
    F(s32, 0x4) = 4;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
  } else if (func_00681890(type, D_007EE540) == 0) {
    F(s32, 0x4) = 5;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE520, 0);
  } else if (func_00681890(type, D_007EE548) == 0) {
    F(s32, 0x4) = 6;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE550, 1);
    F(f32, 0x14) = func_002A37F0(s, node, name, i, D_007EE558, 1.0f);
  } else if (func_00681890(type, D_007EE560) == 0) {
    F(s32, 0x4) = 7;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE520, 0);
  } else if (func_00681890(type, D_007EE568) == 0) {
    F(s32, 0x4) = 8;
    F(f32, 0x10) = func_002A37F0(s, node, name, i, D_007EE578, 0.0f);
  } else if (func_00681890(type, D_007EE580) == 0) {
    F(s32, 0x4) = 9;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE588, 0);
  } else if (func_00681890(type, D_007EE590) == 0) {
    F(s32, 0x4) = 10;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE520, 0);
  } else if (func_00681890(type, D_007EE5A0) == 0) {
    F(s32, 0x4) = 11;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE538, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    func_00681230((E + 24), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
  } else if (func_00681890(type, D_007EE5A8) == 0) {
    F(s32, 0x4) = 12;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE5B0, 0);
    F(f32, 0x14) = func_002A37F0(s, node, name, i, D_007EE558, 0.0f);
  } else if (func_00681890(type, D_007EE5B8) == 0) {
    F(s32, 0x4) = 13;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE5C8, D_007EE480));
    F(f32, 0x30) = func_002A37F0(s, node, name, i, D_007EE5D8, 5.0f);
  } else if (func_00681890(type, D_007EE5E0) == 0) {
    F(s32, 0x4) = 23;
    type = func_002A5690(s, node, name, i, D_007EE5F0, D_007EE600);
    if (func_00681890(type, D_007EE600) == 0) {
        F(s32, 0x14) = 0;
    } else if (func_00681890(type, D_007EE608) == 0) {
        F(s32, 0x14) = 1;
    } else if (func_00681890(type, D_007EE610) == 0) {
        F(s32, 0x14) = 2;
    } else if (func_00681890(type, D_007EE618) == 0) {
        F(s32, 0x14) = 3;
    } else if (func_00681890(type, D_007EE620) == 0) {
        F(s32, 0x14) = 4;
    } else if (func_00681890(type, D_007EE628) == 0) {
        F(s32, 0x14) = 5;
    } else {
        F(s32, 0x14) = 0;
    }
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE630, 0);
    F(s32, 0x18) = func_002A46F0(s, node, name, i, D_007EE638, 0);
    func_00681230((E + 28), D_007EE498, func_002A5690(s, node, name, i, D_007EE5C8, D_007EE480));
  } else if (func_00681890(type, D_007EE640) == 0) {
    F(s32, 0x4) = 19;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE648, D_007EE480));
  } else if (func_00681890(type, D_007EE658) == 0) {
    F(s32, 0x4) = 14;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
  } else if (func_00681890(type, D_007EE660) == 0) {
    F(s32, 0x4) = 15;
    func_00681230((E + 16), D_007EE498, func_002A5690(s, node, name, i, D_007EE660, D_007EE480));
  } else if (func_00681890(type, D_007EE668) == 0) {
    F(s32, 0x4) = 16;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE630, 0);
    type = func_002A5690(s, node, name, i, D_007EE678, D_007EE688);
    if (func_00681890(type, D_007EE688) == 0) {
        F(s32, 0x14) = 0;
    } else if (func_00681890(type, D_007EE690) == 0) {
        F(s32, 0x14) = 1;
    } else if (func_00681890(type, D_007EE698) == 0) {
        F(s32, 0x14) = 2;
    } else if (func_00681890(type, D_007EE6A0) == 0) {
        F(s32, 0x14) = 3;
    } else if (func_00681890(type, D_007EE6A8) == 0) {
        F(s32, 0x14) = 4;
    } else {
        F(s32, 0x14) = 0;
    }
    F(s32, 0x18) = func_002A46F0(s, node, name, i, D_007EE638, 0);
    F(s32, 0x1C) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x20) = func_002A46F0(s, node, name, i, D_007EE6B0, 0);
  } else if (func_00681890(type, D_007EE6B8) == 0) {
    F(s32, 0x4) = 17;
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE6C8, 0);
  } else if (func_00681890(type, D_007EE6D0) == 0) {
    F(s32, 0x4) = 18;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE4B0, 0);
    {
        f32 x = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4D8, 0.0f);
        f32 y = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4E0, 0.0f);
        f32 z = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4E8, 0.0f);
        F(f32, 0x20) = x;
        F(f32, 0x24) = y;
        F(f32, 0x28) = z;
    }
    F(s32, 0x30) = (s32)(func_002A37F0(s, node, name, i, D_007EE4F0, 0.0f) * 65536.0f / 360.0f);
  } else if (func_00681890(type, D_007EE6E0) == 0) {
    F(s32, 0x4) = 20;
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE6F0, 1);
  } else if (func_00681890(type, D_007EE6F8) == 0) {
    F(s32, 0x4) = 21;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 1) != 0;
  } else if (func_00681890(type, D_007EE708) == 0) {
    F(s32, 0x4) = 22;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE718, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE720, 0);
    F(f32, 0x18) = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4D8, 0.0f);
    F(f32, 0x1C) = ScriptTable_GetNestedFloat(s, node, name, i, D_007EE4C8, D_007EE4E0, 0.0f);
  } else if (func_00681890(type, D_007EE730) == 0) {
    F(s32, 0x4) = 24;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE740, 0);
    F(s32, 0x14) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE638, 1);
  } else if (func_00681890(type, D_007EE748) == 0) {
    F(s32, 0x4) = 25;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(f32, 0x14) = func_002A37F0(s, node, name, i, D_007EE520, 0.0f);
    func_00681230((E + 24), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
  } else if (func_00681890(type, D_007EE750) == 0) {
    F(s32, 0x4) = 26;
    func_00681230((E + 24), D_007EE498, func_002A5690(s, node, name, i, D_007EE518, D_007EE480));
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(f32, 0x14) = func_002A37F0(s, node, name, i, D_007EE520, 0.0f);
  } else if (func_00681890(type, D_007EE758) == 0) {
    F(s32, 0x4) = 27;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE768, 0) != 0;
  } else if (func_00681890(type, D_007EE770) == 0) {
    F(s32, 0x4) = 28;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE768, 0) != 0;
  } else if (func_00681890(type, D_007EE780) == 0) {
    F(s32, 0x4) = 29;
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE768, 0) != 0;
  } else if (func_00681890(type, D_007EE798) == 0) {
    F(s32, 0x4) = 30;
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE7A8, 0) != 0;
  } else if (func_00681890(type, D_007EE7B0) == 0) {
    F(s32, 0x4) = 31;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
  } else if (func_00681890(type, D_007EE7C0) == 0) {
    F(s32, 0x4) = 32;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE520, 0);
  } else if (func_00681890(type, D_007EE7C8) == 0) {
    F(s32, 0x4) = 33;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE520, 0);
  } else if (func_00681890(type, D_007EE7D0) == 0) {
    F(s32, 0x4) = 34;
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE7A8, 0) != 0;
  } else if (func_00681890(type, D_007EE7E0) == 0) {
    F(s32, 0x4) = 35;
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x10) = ScriptTable_GetBoolAtIdxKey(s, node, name, i, D_007EE7A8, 0) != 0;
  } else if (func_00681890(type, D_007EE7F0) == 0) {
    F(s32, 0x4) = 36;
    F(s32, 0x10) = func_002A46F0(s, node, name, i, D_007EE510, 0);
    F(s32, 0x14) = func_002A46F0(s, node, name, i, D_007EE7F8, 0);

        }
    }
}
/* CNutsScenario_vfunc00 was func_0038E010 (address 0x0038E010); evidence: analysis/naming/names.csv */
