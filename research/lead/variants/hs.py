import subprocess,sys,os
D=[l for l in os.popen('ls -d /root/projects/rlh/rlh-decomp/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/*/')][0].strip()
def hs(d):
    r=subprocess.run(['gdb','-q','-batch','-ex','set confirm off','-ex','break compute_expr_hash_table','-ex','run','-ex','print expr_hash_table_size','-ex','print max_cuid','-ex','c','-ex','print expr_hash_table_size','-ex','print max_cuid','--args',D+'/cc1plus','-quiet','-O2','-G8','-fno-exceptions','-fno-rtti',d+'/x.cc','-o','/dev/null'],capture_output=True,text=True)
    return [l for l in r.stdout.split('\n') if l.startswith('$')],r.stdout[-300:]
if __name__=='__main__':
    for a in sys.argv[1:]: print(a,hs('dumps/'+a))
