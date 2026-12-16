from fractions import Fraction as F
from math import gcd
from itertools import combinations
from collections import Counter
data = list(map(int,open('sets.txt').read().split()))
assert len(data)==5*267
rows = {tuple(data[i:i+5]) for i in range(0,len(data),5)}
assert len(rows)==267
counts = Counter()
h = F(3,14)
for v in rows:
    assert 0 < v[0] and tuple(sorted(set(v)))==v and gcd(*v)==1
    sums = {a+b for a in v for b in v}
    assert any(all(5*min(a*j%q, -a*j%q)>q for a in v)
               for q in sums for j in range(q//2+1))
    end = F(0)
    bands = [((j-h)/a,(j+h)/a) for a in v for j in range(a+1)]
    for lo,hi in sorted(bands):
        assert lo < end
        end = max(end,hi)
        if end > 1: break
    assert end > 1
    counts[sum(a+b in v for a,b in combinations(v,2))] += 1
assert counts == {1:10,2:252,3:5}
print(counts)
