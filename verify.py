import itertools, json, sys
sys.setrecursionlimit(10000)
def bad_count(n,r,N,s):
    assert len(s)==N*(N-1)//2
    col={}
    for (a,b),ch in zip(itertools.combinations(range(N),2),s):
        c=int(ch); assert 0<=c<r; col[a,b]=c
    # mono triangles per colour as vertex bitmasks
    tris=[[] for _ in range(r)]
    for a,b,c in itertools.combinations(range(N),3):
        if col[a,b]==col[a,c]==col[b,c]:
            tris[col[a,b]].append((1<<a)|(1<<b)|(1<<c))
    full=(1<<r)-1; bad=0; leaves=0
    # enumerate n-sets by recursion; prune subtree once every colour
    # already has a mono triangle inside the chosen vertices
    def rec(start,chosen,mask,sat):
        nonlocal bad,leaves
        if sat==full:
            leaves+=1; return
        if chosen==n:
            leaves+=1; bad+=bin(full^sat).count('1'); return
        if N-start < n-chosen: return
        for v in range(start,N-(n-chosen)+1):
            m2=mask|(1<<v); sat2=sat
            for c in range(r):
                if not (sat>>c)&1:
                    for t in tris[c]:
                        if t & ~m2 == 0: sat2|=1<<c; break
            rec(v+1,chosen+1,m2,sat2)
    rec(0,0,0,0)
    return bad,[len(t) for t in tris]
def main():
    ws=json.load(open('witnesses.json')); ok=True
    for w in ws:
        bad,nt=bad_count(w['n'],w['r'],w['N'],w['colours'])
        print(w['bound'],'bad=',bad,'mono triangles per colour=',nt,flush=True)
        ok &= bad==0
    w=ws[0]
    bad,_=bad_count(w['n'],w['r'],w['N'],'0'*len(w['colours']))
    print('control all-colour-0 bad=',bad); ok &= bad>0
    mut=list(w['colours'])
    for i in range(0,len(mut),37):
        m2=mut.copy(); m2[i]='1' if m2[i]=='0' else '0'
        b,_=bad_count(w['n'],w['r'],w['N'],''.join(m2))
        print('control mutation at',i,'bad=',b)
    try:
        bad_count(10,2,21,'01'); ok=False; print('control truncated NOT rejected')
    except AssertionError: print('control truncated rejected')
    print('PASS' if ok else 'FAIL'); sys.exit(0 if ok else 1)
if __name__=='__main__': main()
