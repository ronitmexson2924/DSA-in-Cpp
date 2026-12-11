/**
 * Problem: LeetCode #88 - Merge Sorted Array
 * Approach 1: Reverse Three-Pointer Merge (Optimal)
 *
 * Time Complexity:  O(m + n)
 * Space Complexity: O(1) auxiliary
 */

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  void merge(vector<int> &nums1, int m, vector<int> &nums2, int n) {
    // using the modified two pointer approach
    int i = m - 1;
    int j = n - 1;
    int k = m + n - 1;
    while (i >= 0 && j >= 0) {
      if (nums1[i] > nums2[j]) {
        nums1[k] = nums1[i];
        i--;
      } else {
        nums1[k] = nums2[j];
        j--;
      }
      k--;
    }
    while (j >= 0) {
      nums1[k] = nums2[j];
      j--;
      k--;
    }
  }
};

namespace {

void verify(vector<int> nums1, int m, vector<int> nums2, int n,
            const vector<int> &expected) {
  Solution sol;
  sol.merge(nums1, m, nums2, n);
  assert(nums1 == expected);
}

} // namespace

int main() {
  verify({1, 2, 3, 0, 0, 0}, 3, {2, 5, 6}, 3, {1, 2, 2, 3, 5, 6});
  verify({1}, 1, {}, 0, {1});
  verify({0}, 0, {1}, 1, {1});
  verify({4, 5, 6, 0, 0, 0}, 3, {1, 2, 3}, 3, {1, 2, 3, 4, 5, 6});

  cout << "[merge-sorted-array/approach1] All test cases passed.\n";
  return 0;
}
