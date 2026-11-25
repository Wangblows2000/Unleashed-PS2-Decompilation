/* Ghidra decompiler output (NOT reconstructed or matching source).
 * program : SLUS_218.46
 * language: r5900:LE:32:default / default
 * entry   : 0x00206ec0
 * size    : 124 bytes (0x7c)
 * body    : 00206ec0 - 00206f3b
 * name    : FUN_00206ec0 (DEFAULT)
 */

void FUN_00206ec0(undefined4 param_1,undefined4 param_2,int param_3,undefined8 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  undefined1 auStack_10 [16];
  
  FUN_000db420(auStack_10,param_3 + 0x70,param_4);
  *(undefined4 *)(param_3 + 0x80) = param_5;
  *(undefined4 *)(param_3 + 0x84) = param_1;
  *(undefined4 *)(param_3 + 0x88) = param_2;
  *(undefined4 *)(param_3 + 0x8c) = param_6;
  return;
}

