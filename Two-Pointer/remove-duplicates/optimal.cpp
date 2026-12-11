/**
 * Problem: LeetCode #26 - Remove Duplicates from Sorted Array
 * Approach: Read/Write Two Pointers (Optimal)
 *
 * Time Complexity:  O(n) — single linear pass across all elements.
 * Space Complexity: O(1) auxiliary — overwrites duplicates in place.
 */

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  int removeDuplicates(vector<int> &nums) {
    int j = 0;
    for (int i = 0; i < nums.size(); i++) {
      if (nums[i] != nums[j]) {
        j++;
        nums[j] = nums[i];
      }
    }
    return j + 1;
  }
};

namespace {

void verify(vector<int> nums, const vector<int> &expected) {
  Solution sol;
  const int k = sol.removeDuplicates(nums);
  assert(k == static_cast<int>(expected.size()));
  assert(vector<int>(nums.begin(), nums.begin() + k) == expected);
}

} // namespace

int main() {
  verify({1, 1, 2}, {1, 2});
  verify({0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4});
  verify({-3, -3, -1, 0, 0, 2}, {-3, -1, 0, 2});
  verify({1, 2, 3, 4}, {1, 2, 3, 4});
  verify({7, 7, 7, 7}, {7});
  verify({42}, {42});

  cout << "[remove-duplicates/optimal] All test cases passed.\n";
  return 0;
}
