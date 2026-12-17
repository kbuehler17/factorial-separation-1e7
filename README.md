# Factorial separation verified for 8 <= n <= 10^7

DOI: 10.5281/zenodo.25309680

**Result.** For every n with 8 <= n <= 10^7 and all m, k >= 2: |n! - m^k| > n.
This checks the factorial separation conjecture (Valmir Krasniqi, arXiv:2610.25661; Formal Conjectures statement
`factorial_separation`, arXiv/2610.25661) up to 10^7. 46,007,673,489 witness tests in the main run plus
3,369,163 in the l = 23 run; 0 unresolved cases. Not formalized in Lean.
The [previous reported check](https://openwitness.net/p/9570) reached n = 100,000. This computation
extends the checked range to n = 10,000,000, a 100-fold increase, with [code and logs
available](https://doi.org/10.5281/zenodo.25309680).

Author: Kevin Buehler (GitHub: Kbuehler17), with AI assistance.

## Contents
- `factorial-separation-1e7-v3.pdf` (+ `.tex`): the reduction, the computation, what was checked.
- `src/sieve.c`: main program (Parts A, B, C). `src/l23.c`: the exponent-23 case.
- `src/bv3_check_mod.py`: exact valuations for the 17 Part B survivors with valuation >= 3.
- `src/brute.py`: brute force by exact integer roots (sympy), used for 8 <= n <= 120.
- `logs/n1e7/`: outputs of the 10^7 run; `flags.txt` is empty (0 unresolved);
  `B_survivors.txt.xz` (3,195,845 lines; sha256 of the uncompressed file in `B_survivors.txt.sha256`).
- `logs/l23/out.txt`, `logs/control/` (positive control and brute force), `logs/smaller/` (10^4..10^6).

## Reproduce (Linux, gcc, Python 3 with sympy)
```
gcc -O2 -o sieve src/sieve.c
gcc -O2 -o l23 src/l23.c
mkdir run && cd run
../sieve 10000000 8 B0 & ../sieve 10000000 8 B1 & wait        # ~4.5 h each, 1 core each
cat B_survivors_0.txt B_survivors_1.txt | sort -n -k1,1 -s > B_survivors.txt
../sieve 10000000 8 C > out.txt 2> err.txt                      # ~4.5 h, 1 core
python3 ../src/bv3_check_mod.py B_survivors.txt                 # expect: max v 3 OK
../l23 10000000                                                 # < 1 s, expect flags=0
```
Expected: `out.txt` first line `N=10000000 tests=46007673489 flags=0 ...` (the `Bsurv=0` there is a
counter only set in B mode), `flags.txt` empty, `B_survivors.txt` sha256 as in `logs/n1e7/B_survivors.txt.sha256`.
Positive control: `../sieve 7 2` flags all nine genuine near-power cases with n <= 7
(4!+1, 5!+1, 7!+1, 3!+3, 3!+2, 4!+3, 5!+5, 2!+2, 3!-2), plus 8 further flags for the
degenerate case 2!-2 = 0, once per prime exponent: no witness prime can reject 0, since
0 mod q is always 0. That case is not a solution (m >= 2) and cannot occur for n >= 8
(n! - n > 0), so the 10^7 run is unaffected; flags.txt in logs/control/ shows all 17 lines.
Single-machine shortcut: `../sieve 10000000 8 ALL` does B and C in one process.

## AI disclosure
The reduction, code, computation and write-up were produced with AI assistance from Fermat, a
mathematics assistant built on Anthropic's Claude Opus 5.5 (model ID claude-opus-5-5), working under
the direction of Kevin Buehler.

## License
Code: MIT. Write-up and data: CC BY 4.0.
