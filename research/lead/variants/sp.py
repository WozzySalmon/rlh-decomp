import re,sys,subprocess
for p in sys.argv[1:]:
    subprocess.run(['./rtl.sh',p,'/tmp/rtl','-dg','-dl','-dS'],capture_output=True); nm=p.split('/')[-1][:-2]
    g=open(f'/tmp/rtl/{nm}.greg').read(); print(p,re.findall(r'Register \d+ now.*',g))
    print([(re.match(r' (\d+)',x)[1],re.findall(r'reg (\d+)',x)) for x in re.split(r'Spilling for insn',g)[1:] if 'reg ' in x[:80]])
    i=g.index('Register dispositions'); print(re.sub(r'\s+',' ',g[i:i+200]))
