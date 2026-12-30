import struct
def normalize(d):
    # Precisely the existing tested 1U/3H pack_main74 normalization.
    b=bytearray(d);offset=32;commands=[]
    for _ in range(struct.unpack_from('<I',d,16)[0]):
        c,n=struct.unpack_from('<II',d,offset);cm=b[offset:offset+n];offset+=n
        if c==14 or (c in (38,41) and not struct.unpack_from('<I',cm,12)[0]):continue
        if c==50:
            cm=cm[:24];struct.pack_into('<I',cm,4,24);struct.pack_into('<I',cm,20,0)
        if c==25 and not cm[8:24].startswith(b'__LINKEDIT'):
            for pos in [32,48]:
                x=struct.unpack_from('<Q',cm,pos)[0];struct.pack_into('<Q',cm,pos,(x+16383)&~16383)
        commands.append(cm)
    cmds=b''.join(commands);b[32:offset]=cmds.ljust(offset-32,b'\0');struct.pack_into('<II',b,16,len(commands),len(cmds));return bytes(b)
