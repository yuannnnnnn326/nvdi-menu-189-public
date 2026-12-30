"""Normalize unsigned ARM64 Mach-O code-signature append point; no signing or signature removal. Only zero-pad unsigned __LINKEDIT and adjust length. Input must be an unsigned, thin ARM64 file with __LINKEDIT at EOF."""
import struct,sys
from pathlib import Path
def align_unsigned_dylib(data):
 b=bytearray(data); assert struct.unpack_from('<IiiI',b,0)[0:2]==(0xfeedfacf,0x0100000c) and struct.unpack_from('<I',b,12)[0]==6
 count,total=struct.unpack_from('<II',b,16);o=32;link=None
 for _ in range(count):
  c,n=struct.unpack_from('<II',b,o); assert n>=8 and o+n<=32+total
  assert c!=0x1d, 'Already signed; never modify signed binary'
  if c==0x19 and b[o+8:o+24].rstrip(b'\0')==b'__LINKEDIT':
   assert link is None
   vm,vs,fo,fs=struct.unpack_from('<4Q',b,o+24);link=(o,vm,vs,fo,fs)
  o+=n
 assert o==32+total and link is not None
 i,vm,vs,fo,fs=link;assert fo+fs==len(b) and vs>=fs and fo%0x4000==0
 pad=(-len(b))%16
 if pad:
  size=fs+pad; b.extend(b'\0'*pad);struct.pack_into('<Q',b,i+48,size)
  if size>vs:struct.pack_into('<Q',b,i+32,(size+0x3fff)&~0x3fff)
 assert len(b)%16==0 and struct.unpack_from('<Q',b,i+40)[0]+struct.unpack_from('<Q',b,i+48)[0]==len(b)
 # Prove all prior bytes except __LINKEDIT size fields remain identical.
 restored=bytearray(b[:len(data)]);restored[i+32:i+40]=data[i+32:i+40];restored[i+48:i+56]=data[i+48:i+56];assert restored==data and all(v==0 for v in b[len(data):])
 return bytes(b),pad
if __name__=='__main__':
 a,b=map(Path,sys.argv[1:3]); result,pad=align_unsigned_dylib(a.read_bytes());
 with b.open('xb') as f:f.write(result)
 print('unsigned signature start aligned:',len(result),'padding:',pad)
