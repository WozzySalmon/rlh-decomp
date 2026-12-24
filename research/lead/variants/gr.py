import re,sys
f=sys.argv[1]; t=open(f'/tmp/rtl/{f}.greg').read(); l=open(f'/tmp/rtl/{f}.lreg').read()
m=re.search(r';; Register dispositions:\n(.*?)\n\n',t,re.S); D={int(a):int(b) for a,b in re.findall(r'(\d+) in (\d+)',m[1])}
print('allocation order',re.search(r';; \d+ regs to allocate:.*',t)[0])
conf=dict((int(a),b) for a,b in re.findall(r';; (\d+) conflicts:(.*)',t)); pref=dict((int(a),b) for a,b in re.findall(r';; (\d+) preferences:(.*)',t))
for r in map(int,re.findall(r' (\d+)(?=[ (]|$)',re.search(r'to allocate:(.*)',t)[1])):
    u=re.search(r'Register %d used (.*?)\n'%r,l)
    print(r,'->',D.get(r),'|',(u[1][:70] if u else ''),'| hard conf',[x for x in conf.get(r,'').split() if int(x)<64],'pref',pref.get(r,''))
