# Erdős #843: worst-case monochromatic subset-sum coverage for 2-coloured squares, extended from R=20 to R=34

Finite computational partial result. #843 is proved (Burr–Erdős; Conlon–Fox–Pham, arXiv:2104.14766); this
does not reprove it and says nothing about the eventual threshold. It extends David Balsa's repository
(erdos-843-squares-colouring-census, R <= 20).

W(R) = max over all 2-colourings of {1²,…,R²} of the number of integers in [0, S_R] (S_R = 1²+…+R²) that are
NOT a sum of distinct squares of a single colour (0 counts as the empty sum, so there are S_R+1 values).
By symmetry 1² is coloured red. Bit i-2 of `mask` set means i² is blue.

## Results (exact; full table in data/results_R1_34.txt)
R=1..20 reproduce his table (W and number of attaining colourings; 3 of his masks differ only by tie choice).
New values:

| R | S_R | W(R) | attaining colourings | smallest attaining mask |
|---|---|---|---|---|
| 21 | 3311 | 2351 | 1 | 1044480 |
| 22 | 3795 | 2739 | 1 | 1398101 |
| 23 | 4324 | 2979 | 1 | 4177920 |
| 24 | 4900 | 3403 | 1 | 5592405 |
| 25 | 5525 | 3741 | 1 | 16744448 |
| 26 | 6201 | 4139 | 1 | 33488896 |
| 27 | 6930 | 4576 | 1 | 66977792 |
| 28 | 7714 | 5050 | 1 | 133955584 |
| 29 | 8555 | 5612 | 1 | 268173312 |
| 30 | 9455 | 6067 | 1 | 536346624 |
| 31 | 10416 | 6640 | 1 | 1072693248 |
| 32 | 11440 | 7257 | 1 | 2145386496 |
| 33 | 12529 | 7893 | 1 | 4290772992 |
| 34 | 13685 | 8511 | 1 | 8585740288 |


## Method
src/w843.cpp: depth-first enumeration of all 2^(R-1) colourings, keeping the red and blue subset-sum
bitsets (S_R+1 bits), updated by `set |= set << i²` at each level; at a leaf popcount(red|blue) gives the
number covered. 2^33 leaves for R=34 in 349 s on 4 cores.

## Verification
- review/rev843.cpp: a different program (from scratch per colouring, std::bitset, no sharing) agrees for
  R = 12, 20..24 (W, number attaining, smallest mask).
- review/vm843.py: Python big-integer recomputation of the stated attaining mask for every R=1..34 gives the
  stated W (34/34). This confirms each W is attained, not that it is the maximum for R > 24.
The maximum over all colourings was independently recomputed only up to R = 24.
OEIS (searched 2026-12-26 with the new values): no matching sequence found.

## Second check before publishing
A second Claude session wrote a separate exhaustive search in plain Python (review/brute843.py: big-integer bitsets, depth-first over all colourings; run as `python brute843.py 1 24`). It reproduced W(R) and the number of attaining colourings for every R = 1..24, including the new values W(21..24) = 2351, 2739, 2979, 3403, each attained once. So the maximum is now independently recomputed up to R = 24 by two programs; for R = 25..34 only the attaining masks are independently checked. David Balsa's submission on this site (7kdtfy, VERIFIED, R ≤ 20) is the previous table.
