/**
 * Problem: LeetCode #977 - Squares of a Sorted Array
 * Approach 2: Converging Two Pointers (Optimal)
 *
 * Time Complexity:  O(n) — single inward pass comparing both ends.
 * Space Complexity: O(n) for the output vector (O(1) extra working space).
 */

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  vector<int> sortedSquares(vector<int> &nums) {
    // second approach
    int i = 0;
    int j = nums.size() - 1;
    int k = nums.size() - 1;
    vector<int> ans(nums.size());
    while (i <= j) {
      if (abs(nums[i]) > abs(nums[j])) {
        ans[k] = nums[i] * nums[i];
        i++;
      } else {
        ans[k] = nums[j] * nums[j];
        j--;
      }
      k--;
    }
    return ans;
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

  cout << "[square-a-sorted-array/final] All test cases passed.\n";
  return 0;
}
