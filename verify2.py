# Independent check via transversal number: P(n) on K_N iff for every
# colour, tau (min vertices meeting all mono triangles) >= N-n+1.
# Bounded search tree for a hitting set of size N-n.
import itertools, json, sys
sys.setrecursionlimit(10000)
def has_hitting(tris,k):
    if k<0: return False
    if not tris: return True
    if k==0: return False
    t=tris[0]
    for v in t:
        rest=[u for u in tris if v not in u]
        if has_hitting(rest,k-1): return True
    return False
ws=json.load(open('witnesses.json')); ok=True
for w in ws:
    n,r,N,s=w['n'],w['r'],w['N'],w['colours']
    assert len(s)==N*(N-1)//2
    col={}
    for (a,b),ch in zip(itertools.combinations(range(N),2),s): col[a,b]=int(ch)
    tris=[[] for _ in range(r)]
    for a,b,c in itertools.combinations(range(N),3):
        if col[a,b]==col[a,c]==col[b,c]: tris[col[a,b]].append((a,b,c))
    res=[(len(tris[c]), not has_hitting(tris[c],N-n)) for c in range(r)]
    print(w['bound'],'(triangles, tau>=N-n+1)=',res,flush=True)
    ok &= all(x[1] for x in res)
print('PASS' if ok else 'FAIL'); sys.exit(0 if ok else 1)
