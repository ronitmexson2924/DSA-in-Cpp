# Remove Duplicates from Sorted Array (LeetCode #26)

| Problem | Difficulty | Patterns | Language |
| --- | --- | --- | --- |
| [Remove Duplicates from Sorted Array — LeetCode #26](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | Easy | Two Pointers (Read / Write) | C++17 |

## Problem Summary

Given an integer array `nums` sorted in **non-decreasing order**, remove duplicates **in-place** so each unique element appears once while preserving relative order. Return `k`, the count of unique elements, leaving the first `k` slots of `nums` holding those unique values.

---

## 1. Breaking Down the Problem

Before jumping into code, notice the invariants hidden in the problem statement:

- **Sorted order guarantees adjacency:** Equal values always appear consecutively (`nums[i] == nums[j]` implies every element between them is equal too). We never need a hash set or tree to detect duplicates.
- **In-place modification (`O(1)` extra space):** We cannot allocate a second vector to return; we must compact unique values directly inside `nums`.
- **Only the prefix `[0 .. k - 1]` matters:** Elements at indices `>= k` are ignored by the caller, so we do not need to erase or resize the underlying vector.
- **Boundary cases matter:**
  - Single-element (`{42}`) or already-unique (`{1, 2, 3, 4}`) arrays should make zero unnecessary writes.
  - All-duplicate arrays (`{7, 7, 7, 7}`) collapse to `k = 1`.
  - Empty input (`{}`) must return `0` safely without indexing `nums[0]`.

---

## 2. Progression of Approaches

| Approach | Time | Auxiliary Space | How It Works | Implementation |
| --- | --- | --- | --- | --- |
| In-Place Left Shifting | `O(n²)` | `O(1)` | Shift remaining elements left whenever a duplicate is hit | [brute-force.cpp](./brute-force.cpp) |
| Read/Write Two Pointers | `O(n)` | `O(1)` | Advance `fast` to scan and `slow` only when a new unique appears | [optimal.cpp](./optimal.cpp) |

### Approach 1 — In-Place Left Shifting (First Principles)

To satisfy the `O(1)` space constraint directly, maintain a logical length `len` and scan from left to right. Whenever `nums[i] == nums[i - 1]`, shift `nums[i + 1 .. len - 1]` left by one slot and decrement `len` (keeping `i` at the same index so runs of 3+ duplicates are also caught).

- **Where the bottleneck is:** Every duplicate forces an `O(n)` shift of the tail. On an array like `[1, 1, 1, ..., 1]`, we shift almost the entire array repeatedly, costing `O(n²)` work just to discard elements we never needed to preserve at the back.

### Approach 2 — Read/Write Two Pointers (Optimal)

Notice what happens if you stop trying to delete duplicates and instead **collect unique elements at the front**:

- Imagine writing unique values into a separate output array `out` — you would just check `nums[fast] != out.back()` in `O(n)` time and `O(n)` space.
- Because we skip duplicates, the write position `slow` always satisfies **`slow <= fast`**. That means we can use the front of `nums` itself as `out` without ever overwriting an element `fast` hasn't read yet!

1. Handle `nums.empty()` by returning `0`.
2. Initialize `slow = 0` (the index of the last confirmed unique element).
3. Scan with `fast` from `1` to `n - 1`:
   - If `nums[fast] == nums[slow]`, it is a duplicate — skip it.
   - If `nums[fast] != nums[slow]`, we found the next unique value: increment `slow` and write `nums[slow] = nums[fast]`.
4. Return `slow + 1` (the count of unique elements).

---

## 3. Trade-Offs & Variations

- **Why not `std::set`?** Dropping elements into a `std::set<int>` takes `O(n log n)` time and `O(n)` space, throwing away the fact that `nums` is already sorted.
- **Generalizing the pattern (LeetCode #80 — At Most `k` Duplicates):** The same read/write invariant extends when up to `k` copies per value are allowed: using `write` as the next-write position (`write = 0`), keep `nums[fast]` whenever `write < k || nums[fast] != nums[write - k]` (e.g., `nums[write - 2]` for at most 2 duplicates).
- **When in-place shifting makes sense:** Practically never for arrays; linked lists can unlink duplicates in `O(1)` per node, whereas contiguous arrays should overwrite via read/write pointers rather than shifting tails.

---

## 4. Key Takeaways

- **Reframe deletion as compaction:** On contiguous arrays, shifting tails on every deletion is `O(n²)`; overwriting the valid prefix with a slow/fast pointer pair is `O(n)`.
- **Exploit sorted structure before choosing data structures:** Sorted input turns global uniqueness into a simple adjacent comparison.
- **Guard boundary assumptions:** Even when problem constraints say `n >= 1`, guarding `nums.empty()` prevents `return slow + 1` from falsely returning `1` on empty input.

---

## 5. Compile & Run

Each file is self-contained with C++17 assertions covering standard, mixed-run, negative-number, already-unique, all-duplicate, single-element, and empty inputs:

```bash
g++ -std=c++17 -Wall -Wextra -Werror brute-force.cpp -o brute-force && ./brute-force
g++ -std=c++17 -Wall -Wextra -Werror optimal.cpp -o optimal && ./optimal
```
