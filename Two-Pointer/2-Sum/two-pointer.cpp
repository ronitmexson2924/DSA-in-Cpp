/**
 * Problem: LeetCode #1 - Two Sum
 * Approach: Sorting + Two Pointers (with Original Index Tracking)
 *
 * Time Complexity:  O(n log n) — dominated by sorting the (value, index) pairs.
 * Space Complexity: O(n) auxiliary — stores (value, original_index) pairs.
 *
 * Key Idea:
 * Sorting lets two inward-moving pointers find a target sum in O(n) steps,
 * eliminating the nested loop. Because the problem requires original indices
 * on an unsorted array, we pair each element with its index before sorting.
 * (If the array were already sorted and values/1-based sorted indices sufficed,
 * two pointers would run in O(n) time and O(1) space — see LeetCode #167.)
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

class Solution {
public:
  std::vector<int> twoSum(const std::vector<int> &nums, int target) {
    const int n = static_cast<int>(nums.size());
    std::vector<std::pair<int, int>> indexed;
    indexed.reserve(n);

    for (int i = 0; i < n; ++i) {
      indexed.emplace_back(nums[i], i);
    }

    std::sort(indexed.begin(), indexed.end());

    int left = 0;
    int right = n - 1;
    while (left < right) {
      const long long sum =
          static_cast<long long>(indexed[left].first) + indexed[right].first;
      if (sum == target) {
        return {indexed[left].second, indexed[right].second};
      }
      if (sum < target) {
        ++left;
      } else {
        --right;
      }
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

  std::cout << "[two-pointer] All test cases passed.\n";
  return 0;
}
