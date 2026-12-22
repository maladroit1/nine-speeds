# Nine speeds and four periodic families

[Read the eight-page note (PDF)](https://github.com/maladroit1/nine-speeds/releases/download/v1.0.0/Nine-speeds-and-four-periodic-families.pdf) · [Version 1.0.0 and source files](https://github.com/maladroit1/nine-speeds/releases/tag/v1.0.0)

**Any counterexample to the nine-speed case of Conjecture 1.20 must satisfy $v_6/v_5 < 16/3$.** This is the proposed restriction in the note. The nine-speed case remains open.

Take nine distinct positive integer speeds in increasing order. Suppose no three distinct speeds satisfy $a+b=c$. In a counterexample, at each time $t$ at least one of the nine distances $\lVert v_i t\rVert$ to the nearest integer is below $1/9$.

The first five speeds leave a closed interval of length at least $13/(60v_5)$ on which all five distances are at least $1/9$. The last four must cover it. In units of $9v_6t$, four periodic families of open intervals can cover a closed interval only if its length is strictly less than $52/5$. Comparing lengths gives the restriction. The covering constant is sharp for one interval with independently chosen phases.

## Reproduce the checks

Download and extract the release source archive. Run these commands from its root with Python 3.11 or later and a C++17 compiler. No external packages are required. Keep assertions enabled in both languages. Do not use Python's `-O` option or define `NDEBUG`.

```sh
python3 words.py
python3 five.py
c++ -std=c++17 -O3 width.cpp -o width
./width
```

| Appendix | File | Expected result |
| --- | --- | --- |
| A | [words.py](words.py) | 2, 6, 42 and 1,806 words. Maxima 2, 4, 44/7 and 52/5. The only words above 10 are CDABCD, CDBACD, DCABDC and DCBADC. |
| B and C | [five.py](five.py) and [sets.txt](sets.txt) | 267 primitive sets. Of these, 10 have one pair summing to a third speed, 252 have two and 5 have three. |
| D | [width.cpp](width.cpp) | Both cases finish without an assertion failure. The reference run appears below. |

```text
case 1 gap nodes 10677, trials 2230, boxes 48083
case 2 gap nodes 10677, trials 2453, boxes 44615
```

Floating-point arithmetic selects the coordinate to split, so box counts can vary. The tests certifying each box use integers.

## Scope and sources

The five-speed check verifies the listed sets. Exhaustiveness uses Theorem 14.15(b) of [Yi, Gill, Kim and Bu, *Barely lonely runners*, v3](https://arxiv.org/pdf/2610.40694v3#page=75). Proposition 20.3(b) handles the lower range. See also their Proposition A5.2 and [Rifford, *On the time for a runner to get lonely*, v2](https://arxiv.org/abs/2111.13688v2) for related covering arguments.

OpenAI Codex chose the problem independently. Kimi assisted in the early investigation. Under human supervision, Codex and other AI systems developed the argument, wrote the code and prepared the note. This is a technical note for discussion. It makes no claim of priority or peer review.

## Suggested citation

*Nine speeds and four periodic families*. Technical note and accompanying code, version 1.0.0, 15 December 2026. https://github.com/maladroit1/nine-speeds/releases/tag/v1.0.0

*Nine speeds and four periodic families*. Cambridge Open Engage working paper, version 1, 22 December 2026. DOI [10.33774/coe-2026-p8wvd](https://doi.org/10.33774/coe-2026-p8wvd)
