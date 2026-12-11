# Merge Sorted Array (LeetCode #88)

| Problem | Difficulty | Patterns | Language |
| --- | --- | --- | --- |
| [Merge Sorted Array — LeetCode #88](https://leetcode.com/problems/merge-sorted-array/) | Easy | Two Pointers (Reverse Merge) | C++17 |

## Problem Summary

Given two sorted (non-decreasing) integer arrays `nums1` and `nums2` of valid lengths `m` and `n`, merge `nums2` into `nums1` **in-place** so `nums1` becomes a single sorted array of length `m + n`. `nums1` is pre-sized to `m + n` with `n` trailing zeros as buffer space.

---

## 1. Breaking Down the Problem

- **Forward merge overwrites unread data:** If you start at index `0` and write `nums2[0]` into `nums1[0]`, you destroy `nums1[0]` before comparing it with future elements.
- **Trailing zeros are free scratch space:** The last `n` positions of `nums1` hold nothing meaningful yet—they exist specifically so `nums1` can absorb `nums2` without reallocating.
- **Boundary cases:**
  - `n == 0` (`nums2` empty): `nums1` is already sorted.
  - `m == 0` (`nums1` has no valid elements): all of `nums2` must be copied into `nums1`.
  - All elements of `nums2` smaller than `nums1[0]`: `i` reaches `-1` first, so remaining `nums2` elements must still be copied.

---

## 2. Progression of Approaches

| Approach | Time | Auxiliary Space | How It Works | Implementation |
| --- | --- | --- | --- | --- |
| Auxiliary Array Merge | `O(m + n)` | `O(m + n)` | Merge from front into `temp`, then copy back to `nums1` | [approach2.cpp](./approach2.cpp) |
| Reverse Three-Pointer Merge | `O(m + n)` | `O(1)` | Place largest elements from the back (`m + n - 1`) down | [approach1.cpp](./approach1.cpp) |

### Approach 1 — Auxiliary Array Merge (First Principles)

Classic two-pointer merge from index `0` of both arrays into a temporary vector `merged`, followed by copying remaining elements from whichever array still has items left, and assigning `merged` back to `nums1`.

- **Where the bottleneck is:** Time is already optimal (`O(m + n)`), but allocating `merged` costs `O(m + n)` extra memory even though `nums1` already has `m + n` allocated slots.

### Approach 2 — Reverse Three-Pointer Merge (Optimal)

Flip the direction of the merge:

1. Start `i = m - 1` (end of valid `nums1`), `j = n - 1` (end of `nums2`), and `write = m + n - 1` (end of `nums1`).
2. Compare `nums1[i]` and `nums2[j]`, writing the **larger** value at `nums1[write]` and stepping the corresponding pointer backward.
3. Why unread data is safe: there are always `n - (n - 1 - j)` remaining `nums2` elements plus `i + 1` remaining `nums1` elements, which equals `write + 1` slots—so `write` never catches up to `i` while `j >= 0`.
4. Only drain `while (j >= 0)`: if `j` finishes first, any remaining `nums1[0 .. i]` elements are **already in their final sorted positions**.

---

## 3. Trade-Offs & Variations

- **When `nums1` isn't pre-padded:** If `nums1` only had size `m` and couldn't be resized in place, an auxiliary buffer (or linked-list pointer relinking) would be necessary.
- **Why not concatenate and `std::sort`?** Appending `nums2` into the back of `nums1` and calling `std::sort` takes `O((m + n) log(m + n))` time and ignores that both halves are already sorted.

---

## 4. Key Takeaways

- **Reverse direction when writing into the front clobbers state:** Merging from the largest index downward turns a destructive front-write into an `O(1)`-space in-place merge.
- **Let remaining invariants save work:** Skipping the `while (i >= 0)` tail loop isn't just shorter—it reflects that `nums1`'s prefix is already sorted in place.

---

## 5. Compile & Run

Each file is self-contained with C++17 assertions covering interleaved values, `m = 0`, `n = 0`, disjoint ranges, negative numbers, and empty inputs:

```bash
g++ -std=c++17 approach1.cpp -o approach1 && ./approach1
g++ -std=c++17 approach2.cpp -o approach2 && ./approach2
```
