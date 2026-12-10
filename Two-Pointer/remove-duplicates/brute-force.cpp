/**
 * Problem: LeetCode #26 - Remove Duplicates from Sorted Array
 * Approach: Brute Force (In-Place Left Shifting)
 *
 * Time Complexity:  O(n^2) worst case — shifting the remaining elements left
 *                   takes O(n) whenever a duplicate is encountered.
 * Space Complexity: O(1) auxiliary — modifies the array in place.
 *
 * Key Idea:
 * Walk through the sorted array tracking the logical length `len`. Whenever
 * nums[i] matches nums[i - 1], shift the suffix [i + 1 .. len - 1] one position
 * left and decrement `len` without advancing `i` (so consecutive duplicates
 * are also checked). Clearly exposes the repeated-shifting bottleneck.
 */

#include <cassert>
#include <iostream>
#include <vector>

class Solution {
public:
  int removeDuplicates(std::vector<int> &nums) {
    int len = static_cast<int>(nums.size());
    int i = 1;
    while (i < len) {
      if (nums[i] == nums[i - 1]) {
        for (int k = i; k + 1 < len; ++k) {
          nums[k] = nums[k + 1];
        }
        --len;
      } else {
        ++i;
      }
    }
    return len;
  }
};

namespace {

void verify(std::vector<int> nums, const std::vector<int> &expected) {
  Solution sol;
  const int k = sol.removeDuplicates(nums);
  assert(k == static_cast<int>(expected.size()));
  assert(std::vector<int>(nums.begin(), nums.begin() + k) == expected);
}

} // namespace

int main() {
  verify({1, 1, 2}, {1, 2});
  verify({0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4});
  verify({-3, -3, -1, 0, 0, 2}, {-3, -1, 0, 2});
  verify({1, 2, 3, 4}, {1, 2, 3, 4});
  verify({7, 7, 7, 7}, {7});
  verify({42}, {42});
  verify({}, {});

  std::cout << "[brute-force] All test cases passed.\n";
  return 0;
}
