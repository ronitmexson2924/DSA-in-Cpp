/**
 * Problem: LeetCode #26 - Remove Duplicates from Sorted Array
 * Approach: Read/Write Two Pointers (Optimal)
 *
 * Time Complexity:  O(n) — single linear pass across all elements.
 * Space Complexity: O(1) auxiliary — overwrites duplicates in place.
 *
 * Key Idea:
 * Because the array is sorted, all duplicates are adjacent. Maintain a `slow`
 * pointer for the last confirmed unique element and scan with `fast`: whenever
 * nums[fast] != nums[slow], advance `slow` and copy nums[fast] there. Since
 * slow <= fast always holds, unread elements are never overwritten.
 */

#include <cassert>
#include <iostream>
#include <vector>

class Solution {
public:
  int removeDuplicates(std::vector<int> &nums) {
    if (nums.empty()) {
      return 0;
    }

    int slow = 0;
    const int n = static_cast<int>(nums.size());
    for (int fast = 1; fast < n; ++fast) {
      if (nums[fast] != nums[slow]) {
        ++slow;
        nums[slow] = nums[fast];
      }
    }
    return slow + 1;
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

  std::cout << "[optimal] All test cases passed.\n";
  return 0;
}
