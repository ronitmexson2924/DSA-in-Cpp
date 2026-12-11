# Squares of a Sorted Array (LeetCode #977)

| Problem | Difficulty | Patterns | Language |
| --- | --- | --- | --- |
| [Squares of a Sorted Array — LeetCode #977](https://leetcode.com/problems/squares-of-a-sorted-array/) | Easy | Two Pointers (Converging Ends) | C++17 |

## Problem Summary

Given an integer array `nums` sorted in **non-decreasing order**, return a new array containing the squares of each number sorted in **non-decreasing order**.

---

## 1. Breaking Down the Problem

- **Why isn't squaring already sorted?** Negative numbers flip order when squared (`-4 < -1`, yet `(-4)² = 16 > (-1)² = 1`).
- **Hidden structure in the input:** The negative prefix squares into **decreasing** order, while the non-negative suffix squares into **increasing** order. That forms a V-shape where the **largest squares always sit at the two ends** (`nums[0]` and `nums[n - 1]`).
- **Boundary cases:**
  - All negative (`{-5, -3, -2, -1}`) or all non-negative (`{0, 1, 2, 3}`).
  - Single element (`{-4}`) or empty input (`{}`).
  - Equal magnitudes on opposite sides (`-3` and `3` both square to `9`).

---

## 2. Progression of Approaches

| Approach | Time | Auxiliary Space | How It Works | Implementation |
| --- | --- | --- | --- | --- |
| Square & Sort | `O(n log n)` | `O(log n)` sort stack | Square every element, then call `std::sort` | [first_approach.cpp](./first_approach.cpp) |
| Converging Two Pointers | `O(n)` | `O(n)` output | Compare extremes (`left`, `right`) and fill result from the back | [final.cpp](./final.cpp) |

### Approach 1 — Square & Sort (First Principles)

Square every element in `nums` and sort the resulting array with `std::sort`.

- **Where the bottleneck is:** `std::sort` takes `O(n log n)` because it treats the squared array as completely arbitrary, ignoring that it is already split into two monotonic halves.

### Approach 2 — Converging Two Pointers (Optimal)

Because the largest square must be either at `left = 0` or `right = n - 1`:

1. Allocate `result` of size `n` and set `pos = n - 1`.
2. While `left <= right`:
   - Compare `nums[left]²` and `nums[right]²`.
   - Write the larger square at `result[pos]`, step that pointer inward (`++left` or `--right`), and decrement `pos`.
3. Filling from **largest to smallest** avoids needing to find the zero-crossing pivot first or reverse the output afterward.

---

## 3. Trade-Offs & Variations

- **Finding the pivot vs. filling from the back:** You could binary-search for the first non-negative element and expand outward (`left` going left, `right` going right) to fill `result` from `0` to `n - 1`. Filling from the back starts directly at `0` and `n - 1` with less code and no binary search.
- **Note on `O(n)` output space:** Returning a new sorted vector inherently requires `O(n)` space for the output; working space beyond `result` is `O(1)`.

---

## 4. Key Takeaways

- **Look for where the extrema live:** Even when a function isn't monotonic overall (a V-shaped parabola of squares), its maximums live at the boundaries, making reverse-fill two pointers immediate.
- **Don't re-sort partially ordered data:** Two monotonic halves can be merged in `O(n)` rather than `O(n log n)`.

---

## 5. Compile & Run

Each file is self-contained with C++17 assertions covering mixed signs, duplicate magnitudes, all-negative, all-non-negative, single-element, and empty inputs:

```bash
g++ -std=c++17 first_approach.cpp -o first_approach && ./first_approach
g++ -std=c++17 final.cpp -o final && ./final
```
