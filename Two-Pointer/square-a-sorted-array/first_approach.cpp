/**
 * Problem: LeetCode #977 - Squares of a Sorted Array
 * Approach 1: Square & Sort
 *
 * Time Complexity:  O(n log n)
 * Space Complexity: O(log n) auxiliary (std::sort stack)
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  vector<int> sortedSquares(vector<int> &nums) {
    for (int i = 0; i < nums.size(); i++) {
      nums[i] = nums[i] * nums[i];
    }
    sort(nums.begin(), nums.end());
    return nums;
  }
};

namespace {

void verify(vector<int> nums, const vector<int> &expected) {
  Solution sol;
  assert(sol.sortedSquares(nums) == expected);
}

} // namespace

int main() {
  verify({-4, -1, 0, 3, 10}, {0, 1, 9, 16, 100});
  verify({-7, -3, 2, 3, 11}, {4, 9, 9, 49, 121});
  verify({-5, -3, -2, -1}, {1, 4, 9, 25});
  verify({0, 1, 2, 3}, {0, 1, 4, 9});
  verify({-4}, {16});

  cout << "[square-a-sorted-array/first_approach] All test cases passed.\n";
  return 0;
}
