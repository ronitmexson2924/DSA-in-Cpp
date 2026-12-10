/**
 * Problem: LeetCode #1 - Two Sum
 * Approach: Brute Force (Nested Loops)
 *
 * Time Complexity:  O(n^2) — checks every unique pair (i, j) with i < j.
 * Space Complexity: O(1) auxiliary — uses no extra data structures.
 *
 * Key Idea:
 * Start from first principles by testing all distinct index pairs until
 * nums[i] + nums[j] == target. Useful as a baseline and when O(1) extra
 * space is strictly required on an immutable, unsorted array.
 */

#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
class Solution {
public:
  vector<int> twoSum(const vector<int> &nums, int target) {
    const int n = static_cast<int>(nums.size());
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (static_cast<long long>(nums[i]) + nums[j] == target) {
          return {i, j};
        }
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
  verify({2, 7, 11, 15}, 9, true); // Standard case
  verify({3, 2, 4}, 6, true);      // Must not reuse index 0 twice
  verify({3, 3}, 6, true);         // Duplicate values at distinct indices
  verify({-3, 4, 3, 90}, 0, true); // Negative + positive summing to zero
  verify({1, 2, 3}, 10, false);    // No valid pair
  verify({}, 0, false);            // Empty input

  cout << "[brute-force] All test cases passed.\n";
  return 0;
}
