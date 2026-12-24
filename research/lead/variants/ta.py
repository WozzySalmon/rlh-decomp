def tryall(F,lo,hi,lab):
    R_=lambda x:re.sub(r'-?\d+\(|0x\w+$|-?\d{4,}','#(',x)
    def go(k):
        v,a,b=seqs((n,'t_'+re.sub(r'\W','',str(k))),F[k]); m=re.search(r'\((\d+) word',v); w=int(m[1]) if m else (0 if v.startswith('MATCH') else 999)
        return (sum(R_(x)!=R_(y) for x,y in zip(a[lo//4:hi//4],b[lo//4:hi//4])),w),str(k),v[:40]
    with ThreadPoolExecutor(22) as ex: R=sorted(ex.map(go,F))
    print(lab,len(F),R[:5]); return R
