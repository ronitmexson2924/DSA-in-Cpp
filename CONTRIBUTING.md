# Repository Presentation & Upload Guide

This guide documents the exact standards used to keep every problem folder and the root [README.md](./README.md) clean, consistent, and interview-ready before pushing to GitHub.

---

## 1. Folder & File Naming Conventions

Group problems under their primary pattern directory using `kebab-case` for problem folders:

```text
<Pattern>/
└── <problem-name>/
    ├── README.md        # Problem breakdown, progression, trade-offs, and run commands
    ├── brute-force.cpp  # First-principles baseline
    ├── <pattern>.cpp    # Optional intermediate pattern solution (when distinct from optimal)
    └── optimal.cpp      # Optimal solution
```

- **Avoid generic or draft filenames** like `main.cpp`, `approach1.cpp`, `first_approach.cpp`, or `final.cpp`. Rename them to reflect the progression (`brute-force.cpp`, `<pattern>.cpp`, `optimal.cpp`).
- **Keep empty placeholder files out of commits** until a problem has working, tested code and its `README.md`.

---

## 2. C++17 Code Standards

Every `.cpp` file should be **self-contained, warning-free, and runnable locally**:

1. **Header Docblock** — Start each file with a short block comment listing:
   - Problem title & number (e.g., `LeetCode #88 - Merge Sorted Array`)
   - Approach name
   - Time Complexity & Auxiliary Space Complexity (with a 1-line justification)
   - `Key Idea:` explaining *why* the approach works in 2–4 lines
2. **Explicit Standard Headers & Namespace Hygiene**
   - Include only what the file uses (`<algorithm>`, `<cassert>`, `<iostream>`, `<unordered_map>`, `<vector>`, etc.).
   - Use `std::` explicitly instead of `using namespace std;` at global scope.
3. **Zero Compiler Warnings**
   - Convert `.size()` via `static_cast<int>(nums.size())` before comparing with signed `int` loop indices (`-Wsign-compare`).
   - Guard boundary inputs (such as empty vectors `if (nums.empty()) return 0;`) and use `long long` where integer sums could overflow 32-bit `int`.
4. **Standalone `Solution` + Local Test Driver**
   - Keep `class Solution` cleanly at the top so it matches LeetCode's signature.
   - Add an anonymous `namespace` helper `verify(...)` and `int main()` at the bottom using `assert(...)` across standard, duplicate, negative, single-element, and empty test cases.

---

## 3. Problem `README.md` Template

Each problem folder gets a `README.md` that walks a reviewer through *how* the solution was derived, not just the final code:

1. **Header & Metadata Table** — Problem link, Difficulty, Patterns, Language (`C++17`).
2. **Problem Summary** — 1–2 sentences in your own words (do not paste verbatim problem descriptions).
3. **`1. Breaking Down the Problem`** — Key constraints, invariants, and edge cases that shape the design.
4. **`2. Progression of Approaches`**
   - A summary table comparing `Approach | Time | Auxiliary Space | How It Works | Implementation` with relative links (`./brute-force.cpp`, `./optimal.cpp`).
   - Brief subsections explaining the brute-force bottleneck and the exact insight that unlocks each improvement.
5. **`3. Trade-Offs & Variations`** — When a different approach applies, or how the invariant extends to follow-up problems.
6. **`4. Key Takeaways`** — 2–3 transferable mental models for unseen problems.
7. **`5. Compile & Run`** — Copy-pasteable `g++ -std=c++17 -Wall -Wextra -Werror` commands.

---

## 4. Root `README.md` Maintenance

Whenever a new problem folder is ready for GitHub:

- Add a single row to the **Solved Problems** table in [README.md](./README.md) with:
  - Pattern
  - Problem title + LeetCode link
  - Approaches Covered
  - Best Time / Space
  - Relative link to `./<Pattern>/<problem-name>/README.md`
- **Only index completed problems.** Leave unstarted pattern folders unlisted until they contain tested code and documentation.

---

## 5. Pre-Push GitHub Checklist

Before committing and pushing changes:

1. **Compile and run every modified/new `.cpp` file with strict flags:**
   ```bash
   g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror file.cpp -o /tmp/test_bin && /tmp/test_bin && rm -f /tmp/test_bin
   ```
2. **Never commit build artifacts or OS clutter:** Delete any local compiled binaries (`a.out`, `optimal`, `brute-force`, `*.exe`) and avoid committing `.DS_Store`.
3. **Verify all relative Markdown links** (`./brute-force.cpp`, `./optimal.cpp`, `./Two-Pointer/<problem>/README.md`) match the exact folder and file names.
4. **Check `git status` and `git diff`** to confirm no empty files or half-finished drafts are staged.
