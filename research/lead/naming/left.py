"""left.py ROOT OUT.json: every placeholder field still in the structures (one line may declare several), with its comment"""
import re,glob,sys,json,collections
ROOT=sys.argv[1].rstrip('/')+'/'
PH=re.compile(r'^(?:(?:alt_)?(?:unknown|field|word|words|half|byte|bytes|saved|swarm_field|param|arg|answer|value|val|reserved|spare|data|dw|w|h|b|f|s|c|i|u|x)_?(?:[0-9a-f]{2,3}|\d+)(?:_\w+)?|\w+_(?:word|field|unknown)_?\d\w*|.*unknown.*)$')
out=[]
for f in sorted(glob.glob(ROOT+'include/*.h')+glob.glob(ROOT+'src/*.c')):
    t=open(f).read(); 
    for m in re.finditer(r'(struct|union)\s*(\w+)?\s*\{',t):
        d=0;i=m.end()-1
        while i<len(t):
            if t.startswith('/*',i): i=t.index('*/',i)+2; continue
            if t[i]=='{': d+=1
            if t[i]=='}':
                d-=1
                if d==0: break
            i+=1
        tail=re.match(r'\s*(?:__attribute__\(\([^;]*\)\)\s*)?(\w+)?',t[i+1:]); nm=(tail and tail.group(1)) or m.group(2) or '?'
        b=t[m.end():i]
        for q in re.finditer(r'^[ \t]*((?:const |volatile |unsigned |signed |struct |union |enum )*\w+[ \*]+)([^;/{}()]*?)(?:\s*:\s*\d+)?;[ \t]*(/\*.*?\*/)?',b,re.M|re.S):
            for n in re.findall(r'(\w+)((?:\[[^\]]*\])*)(?:\s*,|\s*$)',q.group(2)):
                if PH.match(n[0]): out.append(dict(file=f.replace(ROOT,''),struct=nm,field=n[0],type=q.group(1).strip(),arr=n[1],comment=' '.join((q.group(3) or '').split())))
u={(o['file'],o['struct'],o['field']):o for o in out}; out=list(u.values())
json.dump(out,open(sys.argv[2],'w'),indent=0)
print(len(out),'left; without a comment:',sum(not o['comment'] for o in out)); print(collections.Counter(re.sub(r'[0-9].*','',o['field']) for o in out).most_common(40))
