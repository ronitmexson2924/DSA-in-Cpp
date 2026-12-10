# Two Sum (LeetCode #1)

| Problem | Difficulty | Patterns | Language |
| --- | --- | --- | --- |
| [Two Sum — LeetCode #1](https://leetcode.com/problems/two-sum/) | Easy | Two Pointers, Hash Map | C++17 |

## Problem Summary

Given an unsorted integer array `nums` and an integer `target`, return the **indices** of two distinct elements (`i != j`) whose values add up to `target`.

---

## 1. Breaking Down the Problem

Before writing any code, a few constraints shape the design:

- **Original indices must be preserved:** Because `nums` is unsorted and the return value is indices (not values), sorting `nums` directly would discard the original positions.
- **No self-reuse (`i != j`):** On `nums = [3, 2, 4]` with `target = 6`, `3 + 3 = 6` is invalid because index `0` cannot be paired with itself.
- **Duplicate values are valid:** On `nums = [3, 3]` with `target = 6`, `{0, 1}` *is* valid because the two `3`s live at distinct indices.
- **Negative numbers and zeros:** On `nums = [-3, 4, 3, 90]` with `target = 0`, values larger than `target` cannot be skipped blindly.
- **Overflow awareness:** Using `long long` when adding two integers or computing complements prevents signed 32-bit overflow on extreme inputs.

---

## 2. Progression of Approaches

| Approach | Time | Auxiliary Space | How It Works | Implementation |
| --- | --- | --- | --- | --- |
| Brute Force | `O(n²)` | `O(1)` | Test every unique pair `(i, j)` | [brute-force.cpp](./brute-force.cpp) |
| Sorting + Two Pointers | `O(n log n)` | `O(n)` | Sort `(value, index)` pairs and converge inward | [two-pointer.cpp](./two-pointer.cpp) |
| Single-Pass Hash Map | `O(n)` avg | `O(n)` | Lookup `target - nums[i]` while scanning once | [optimal.cpp](./optimal.cpp) |

### Approach 1 — Brute Force (First Principles)

Start with the direct definition: check every pair `(i, j)` with `i < j` until `nums[i] + nums[j] == target`.

- **Where the bottleneck is:** For every element `nums[i]`, we perform an `O(n)` linear scan over the remaining array just to answer one question: *"Does `target - nums[i]` exist?"*

### Approach 2 — Sorting + Two Pointers (Pattern & Constraint Trade-Off)

Sorting introduces order, which eliminates the nested scan:

1. Store `{nums[i], i}` pairs so original indices survive sorting.
2. Sort the pairs by value in `O(n log n)`.
3. Place `left = 0` at the smallest value and `right = n - 1` at the largest:
   - If `sum < target`, move `left++` to increase the sum.
   - If `sum > target`, move `right--` to decrease the sum.
   - If `sum == target`, return the preserved original indices.

> **Why this matters in interviews:** If the array were already sorted (as in **Two Sum II — LeetCode #167**) or only values were required (as in **3Sum**), Two Pointers runs in **`O(n)` time and `O(1)` auxiliary space**. Here, preserving original indices on unsorted input requires `O(n)` extra space and `O(n log n)` time for sorting.

### Approach 3 — Single-Pass Hash Map (Optimal Time)

Instead of sorting to speed up the search for `complement = target - nums[i]`, remember previously visited values in a hash map (`value -> index`) for `O(1)` average lookup.

The crucial invariant is the **order of operations** inside the loop:
1. Check whether `target - nums[i]` is already in `seen`.
2. **Only afterward**, insert `{nums[i], i}` into `seen`.

Checking *before* inserting prevents an element from matching itself (`i != j`) and naturally handles duplicate values like `[3, 3]` when the second `3` arrives.

---

## 3. Choosing the Right Trade-Off

- **Best runtime (`O(n)`):** Use **Single-Pass Hash Map** ([optimal.cpp](./optimal.cpp)).
- **Sorted input or `k`-Sum extension:** Use **Two Pointers** ([two-pointer.cpp](./two-pointer.cpp)) — it drops to `O(n)` time and `O(1)` space once the input is sorted.
- **Strict `O(1)` extra space on an immutable, unsorted array:** **Brute Force** ([brute-force.cpp](./brute-force.cpp)) is optimal on space.

---

## 4. Key Takeaways

- **Reframe two-variable search into single-value lookup:** Rewrite `a + b == target` as `b == target - a`.
- **Watch what the output requires:** Returning **values** vs. **original indices** determines whether sorting in place is legal.
- **Let loop invariants eliminate edge cases:** Looking up before inserting removes special-case checks for self-pairing and duplicate values.

---

## 5. Compile & Run

Each file is self-contained with C++17 assertions covering standard, duplicate-value, negative-number, no-solution, and empty inputs:

```bash
g++ -std=c++17 -Wall -Wextra -Werror brute-force.cpp -o brute-force && ./brute-force
g++ -std=c++17 -Wall -Wextra -Werror two-pointer.cpp -o two-pointer && ./two-pointer
g++ -std=c++17 -Wall -Wextra -Werror optimal.cpp -o optimal && ./optimal
```
