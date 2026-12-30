# Erdős #129: finite lower bounds R(10;3,2), R(10;3,3), R(11;3,2), R(11;3,3)

Author: David Balsa <davidbp87@gmail.com>
Date: 2026-12-30

## Claim (finite partial result only)

With the literal definition used in the Erdős Problem a Day submissions on
#129 — R(n;3,r) is the least N such that every r-colouring of the edges of
K_N has an n-set containing no triangle in at least one colour — we give
explicit colourings witnessing

- R(10;3,2) >= 22   (colouring of K_21, 2 colours)
- R(10;3,3) >= 19   (colouring of K_18, 3 colours)
- R(11;3,2) >= 25   (colouring of K_24, 2 colours)
- R(11;3,3) >= 24   (colouring of K_23, 3 colours)

i.e. in each colouring, every n-set contains a monochromatic triangle of
each of the r colours. By monotonicity in n these also give the same lower
bounds for all larger n at the same r (weaker than the exponential bounds
for large n; no asymptotic claim is made).

This does NOT settle Erdős #129 (the growth of R(n;3,r); the C^{sqrt n}
bound is already disproved by Girão for r=2 and claimed disproved for all
fixed r by Zhu), gives no upper bound and no exact value, and #129 carries
no prize in the sources checked. It is a finite partial result.

## Context / prior bounds located

EPAD submissions located 2026-12-30: n=6,7 exact rows and R(8;3,2)>=15
(backlands420, 9qrs9r, VERIFIED 2026-12-22); row n=8 exact
(6jduqe, PARTIAL); R(9;3,2)>=20 (kisbz5, VERIFIED); row n=9 for r>=5 exact
and lower bounds 18,17,17 for r=2,3,4 (pmq7az, VERIFIED); large-k exact
values (bc23c6, VERIFIED). No bound for n=10 or n=11 was located in those
submissions or in the searches in NOVELTY.md; monotonicity from n=9 gives
only R(10;3,2)>=20 and R(10;3,3)>=17. Negative searches are not a proof of
priority; see NOVELTY.md for gaps.

## Witnesses

`witnesses.json`: for each bound, the colour of edge (i,j), i<j, in
lexicographic order, as a digit string over {0,...,r-1}.

## How to check

    python3 verify.py    # enumerates n-sets (pruned recursion), counts bad
    python3 verify2.py   # independent: triangle transversal tau >= N-n+1

Both are standard-library only and end with PASS/FAIL. verify.py includes
negative controls (all-one-colour colouring is rejected with bad>0,
single-edge mutations, truncated string rejected).

The witnesses were found by simulated annealing (`search_anneal.c`,
minimising the number of (n-set, colour) pairs with no monochromatic
triangle); the search is not part of the proof. An earlier version of the
search had an array-size bug for n=11 whose spurious witnesses were caught
by verify.py/verify2.py and discarded; the shipped witnesses pass both.

## Disclosure

David Balsa authorised this work and its submission but did not personally
check the mathematics or code. The search, verification code and text were
produced by Muse (Meta) Spark 1.3. Consent to publish/submit: yes.
No peer review. Published != sent != registered.
