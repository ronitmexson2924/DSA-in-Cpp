# DSA-in-Cpp

> Studying isn't about the number of questions you've solved or the types of problems you already recognize — it's about how your mind approaches and solves a problem you've never seen before.

## Philosophy

Just like life, problems are unpredictable. Grinding hundreds of questions and memorizing problem types only carries you so far; the moment an unfamiliar problem appears, memorized solutions fall short.

This repository intentionally keeps the **problem count small**. Instead of chasing volume, the focus here is on learning *how* to think through new problems in C++ — building the reasoning, intuition, and adaptability to figure things out from scratch.

## Problem-Solving Approach

Rather than jumping straight to the final code, the focus is on working through each problem methodically:

1. **Break Down the Problem** — Clarify constraints, trace small examples by hand, and surface edge cases.
2. **Start from First Principles** — Establish a straightforward brute-force solution to understand the problem's core mechanics.
3. **Spot the Bottleneck** — Identify redundant work or hidden structure that points toward a better approach.
4. **Implement in C++** — Write clean, readable C++ and reason through time and space complexity.
5. **Capture the Insight** — Summarize the shift in thinking so the mindset carries over to unseen problems.

## Core Principles

- **Depth over volume:** Fewer questions, explored thoroughly.
- **Thinking over memorizing:** Focus on *why* an approach works, not just *what* the code looks like.
- **Comfort with the unfamiliar:** Train how to navigate unpredictable problems with clarity.

## Repository Structure

Problems are grouped by underlying problem-solving pattern. Each solved problem lives in its own directory structured to trace the full thinking progression:

```text
<Pattern>/
└── <Problem-Name>/
    ├── README.md        # Breakdown, intuition, trade-offs, and key takeaways
    ├── brute-force.cpp  # First-principles baseline + local assertions
    ├── <pattern>.cpp    # Pattern-driven intermediate approach (when applicable)
    └── optimal.cpp      # Optimal solution + local assertions
```

Every `.cpp` file uses standard **C++17**, compiles standalone with `-Wall -Wextra -Werror`, and includes self-contained test assertions covering edge cases. See [CONTRIBUTING.md](./CONTRIBUTING.md) for the full folder, code, and documentation checklist used across this repository.

## Solved Problems

| Pattern | Problem | Approaches Covered | Best Time / Space | Walkthrough |
| --- | --- | --- | --- | --- |
| Two-Pointer / Hash Map | [Two Sum (LeetCode #1)](https://leetcode.com/problems/two-sum/) | Brute Force, Sorting + Two Pointers, Single-Pass Hash Map | `O(n)` / `O(n)` | [Notes & Code](./Two-Pointer/2-Sum/README.md) |
| Two-Pointer | [Remove Duplicates from Sorted Array (LeetCode #26)](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | In-Place Shifting (Brute Force), Read/Write Two Pointers | `O(n)` / `O(1)` | [Notes & Code](./Two-Pointer/remove-duplicates/README.md) |
| Two-Pointer | [Merge Sorted Array (LeetCode #88)](https://leetcode.com/problems/merge-sorted-array/) | Auxiliary Array Merge, Reverse Three-Pointer Merge | `O(m + n)` / `O(1)` | [Notes & Code](./Two-Pointer/merge-sorted-array/README.md) |
| Two-Pointer | [Squares of a Sorted Array (LeetCode #977)](https://leetcode.com/problems/squares-of-a-sorted-array/) | Square & Sort, Converging Two Pointers | `O(n)` / `O(n)` | [Notes & Code](./Two-Pointer/square-a-sorted-array/README.md) |

## Running a Solution Locally

Navigate into any problem folder and compile any approach directly with a C++17 compiler:

```bash
g++ -std=c++17 -Wall -Wextra -Werror optimal.cpp -o optimal && ./optimal
```
