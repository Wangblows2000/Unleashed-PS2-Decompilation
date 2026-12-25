import sys,struct,os; sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import r59
b=open(os.environ['EE_ELF'],'rb').read(); w=lambda a:struct.unpack_from('<I',b,0x200+a-0xD0000)[0]
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
for a in range(lo,hi,4):
    m,o=r59.d(w(a),a); print('%X %s %s'%(a,m,', '.join('%s(%s)'%x if isinstance(x,tuple) else str(x) for x in o)))
