/**
 * Problem: LeetCode #1 - Two Sum
 * Approach: Single-Pass Hash Map (Optimal Time)
 *
 * Time Complexity:  O(n) average — one hash map lookup and insert per element.
 * Space Complexity: O(n) auxiliary — stores at most n value-to-index entries.
 *
 * Key Idea:
 * Instead of scanning all prior elements (or sorting) to find target - nums[i],
 * remember each seen value's index in a hash map. Looking up the complement
 * before inserting the current element guarantees distinct indices (i != j)
 * and handles duplicate values cleanly in a single pass.
 */

#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

class Solution {
public:
  std::vector<int> twoSum(const std::vector<int> &nums, int target) {
    const int n = static_cast<int>(nums.size());
    std::unordered_map<long long, int> seen;
    seen.reserve(nums.size());

    for (int i = 0; i < n; ++i) {
      const long long complement = static_cast<long long>(target) - nums[i];
      if (const auto it = seen.find(complement); it != seen.end()) {
        return {it->second, i};
      }
      seen.emplace(nums[i], i);
    }

    return {};
  }
};

namespace {

void verify(const std::vector<int> &nums, int target, bool expect_found) {
  Solution sol;
  const std::vector<int> ans = sol.twoSum(nums, target);
  if (!expect_found) {
    assert(ans.empty());
    return;
  }
  assert(ans.size() == 2);
  assert(ans[0] != ans[1]);
  assert(ans[0] >= 0 && ans[0] < static_cast<int>(nums.size()));
  assert(ans[1] >= 0 && ans[1] < static_cast<int>(nums.size()));
  assert(static_cast<long long>(nums[ans[0]]) + nums[ans[1]] == target);
}

} // namespace

int main() {
  verify({2, 7, 11, 15}, 9, true);   // Standard case
  verify({3, 2, 4}, 6, true);        // Must not reuse index 0 twice
  verify({3, 3}, 6, true);           // Duplicate values at distinct indices
  verify({-3, 4, 3, 90}, 0, true);   // Negative + positive summing to zero
  verify({1, 2, 3}, 10, false);      // No valid pair
  verify({}, 0, false);              // Empty input

  std::cout << "[optimal] All test cases passed.\n";
  return 0;
}
