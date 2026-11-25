# FUN_006ff170  r5900:LE:32:default / default  (32 bytes)
006ff170:  80100500  sll v0,a1,0x2
006ff174:  21104500  addu v0,v0,a1
006ff178:  c0100200  sll v0,v0,0x3
006ff17c:  21104400  addu v0,v0,a0
006ff180:  2400428c  lw v0,0x24(v0)
006ff184:  04004230  andi v0,v0,0x4
006ff188:  0800e003  jr ra
006ff18c:  2b100200  _sltu v0,zero,v0
