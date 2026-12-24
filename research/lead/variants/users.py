"""users.py HEADER.h...: every src/ file that includes one of these headers, directly or through another header"""
import re,sys,glob,os
R='/root/projects/rlh/rlh-decomp'
inc=lambda p:set(re.findall(r'^#include "([^"]+)"',open(p).read(),re.M))
H={os.path.basename(p):inc(p) for p in glob.glob(R+'/include/*.h')}
want=set(sys.argv[1:]); grew=True
while grew:
    new={h for h,i in H.items() if i&want}-want; grew=bool(new); want|=new
print(' '.join(sorted('src/'+os.path.basename(p) for p in glob.glob(R+'/src/*.c') if inc(p)&want)))
