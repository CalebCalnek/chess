---
title: Data Structures
---

# Piece Storage

Let $n$ be the number of pieces and let $m$ be number of squares in a side of
the board.

## Board Matrix

Pros

- $O(1)$ piece lookup by square
- board drawing can be done in one pass

Cons

- $O(m^2)$ piece lookup by piece identifier
- larger space cost

Space Complexity

- $O(m^2)$

## Compact Piece List

Pros

- $O(1)$ piece lookup by piece identifier
- smaller space cost

Cons

- $O(n)$ piece lookup by square
- board drawing requires two passes: one for squares and one for pieces

Space Complexity

- $O(n)$

## Matrix and List

Pros

- $O(1)$ piece lookup by piece identifier
- $O(1)$ piece lookup by square
- board drawing can be done in one pass

Cons

- larger space cost

Space Complexity

- $O(m^2) + O(n)$

