from fractions import Fraction as F
from math import gcd

def bound(word, names):
    basis = names[::-1]
    def row(c, z, coeff):
        return (c, z) + tuple(coeff(i) for i in basis)
    rows = {row(1, 0, lambda i: -int(i == names[0])),
            row(0, 0, lambda i: int(i == names[-1])),
            row(0, -1, lambda i: 2*word.count(i))}
    for x,y in zip(names,names[1:]):
        rows.add(row(0,0,lambda i: int(i==x)-int(i==y)))
    for j,x in enumerate(word):
        k = word.find(x,j+1)
        if k >= 0:
            rows.add(row(0,0,lambda i: 2*word[j+1:k].count(i)-7*int(i==x)))
    for label in names:
        pos = [p for p in rows if p[-1] > 0]
        neg = [n for n in rows if n[-1] < 0]
        rows = {r[:-1] for r in rows if r[-1] == 0}
        for p in pos:
            for n in neg:
                r = tuple(p[-1]*v - n[-1]*u for u,v in zip(p[:-1],n[:-1]))
                g = gcd(*r)
                if g: rows.add(tuple(v//g for v in r))
    return min(F(c,-t) for c,t in rows if t < 0)

words = ['']
for names in ('D','CD','BCD','ABCD'):
    words += [l+names[0]+r for l in words for r in words]
    result = {w:bound(w,names) for w in words}
    print(len(result), max(result.values()))
    if names != 'ABCD': assert max(result.values()) < 7

print([w for w,v in result.items() if v > 10])
def crossed(w):
    return len(w)==6 and w[:2]==w[4:] and len(set(w))==4
for k in range(1,5):
    print(k, max(v/2 for w,v in result.items() if not crossed(w)
                 and sum(w.count(x)==1 for x in names)==k))
