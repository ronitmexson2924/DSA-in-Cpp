/**
 * Problem: LeetCode #88 - Merge Sorted Array
 * Approach 2: Extra-Space Merge
 *
 * Time Complexity:  O(m + n)
 * Space Complexity: O(m + n) auxiliary
 */

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  void merge(vector<int> &nums1, int m, vector<int> &nums2, int n) {
    // using the modified two pointer approach
    // second approach
    vector<int> temp;
    int i = 0, j = 0;
    while (i < m && j < n) {
      if (nums1[i] < nums2[j]) {
        temp.push_back(nums1[i]);
        i++;
      } else {
        temp.push_back(nums2[j]);
        j++;
      }
    }
    while (i < m) {
      temp.push_back(nums1[j]);
      i++;
    }
    while (j < n) {
      temp.push_back(nums2[j]);
      j++;
    }
    nums1 = temp;
  }
};

int main() {
  Solution sol;
  vector<int> nums1 = {1, 2, 3, 0, 0, 0};
  vector<int> nums2 = {2, 5, 6};
  sol.merge(nums1, 3, nums2, 3);
  assert((nums1 == vector<int>{1, 2, 2, 3, 5, 6}));

  cout << "[merge-sorted-array/approach2] Sample test case passed.\n";
  return 0;
}
