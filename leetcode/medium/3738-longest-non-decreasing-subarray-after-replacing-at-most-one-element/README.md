# Longest Non-Decreasing Subarray After Replacing at Most One Element

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

You are given an integer array `nums`.

You are allowed to replace  **at most**  one element in the array with any other integer value of your choice.

Return the length of the  **longest non-decreasing subarray**  that can be obtained after performing at most one replacement.

An array is said to be  **non-decreasing**  if each element is greater than or equal to its previous one (if it exists).

 

Original
C++
 **Example 1:** 

 **Input:**  nums = [1,2,3,1,2]

 **Output:**  4

 **Explanation:** 

Replacing `nums[3] = 1` with 3 gives the array [1, 2, 3, 3, 2].

The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.

 **Example 2:** 

 **Input:**  nums = [2,2,2,2,2]

 **Output:**  5

 **Explanation:** 

All elements in `nums` are equal, so it is already non-decreasing and the entire `nums` forms a subarray of length 5.

 

 **Constraints:** 

- 1 <= nums.length <= 105
- -109 <= nums[i] <= 109​​​​​​​

## Solution

**Language:** C++  
**Runtime:** 17 ms (beats 84.50%)  
**Memory:** 174.1 MB (beats 98.52%)  
**Submitted:** 2026-12-16T06:20:07.509Z  

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int ans = 1, prevKeep = 0, keep = 1, changed = 1;
        int n = nums.size();

        for (int i = 1; i < n; i++) {
            bool ordered = nums[i] >= nums[i - 1];
            int nextChanged = ordered ? changed + 1 : 2;

            if (i >= 2 && nums[i] >= nums[i - 2]) {
                nextChanged = max(nextChanged, prevKeep + 2);
            }

            ans = max({ans, keep + 1, nextChanged});
            prevKeep = keep;
            keep = ordered ? keep + 1 : 1;
            changed = nextChanged;
        }

        return ans;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)