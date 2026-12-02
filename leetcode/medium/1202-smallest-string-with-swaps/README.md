# Smallest String With Swaps

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

You are given a string `s`, and an array of pairs of indices in the string `pairs` where `pairs[i] = [a, b]` indicates 2 indices(0-indexed) of the string.

You can swap the characters at any pair of indices in the given `pairs`  **any number of times**.

Return the lexicographically smallest string that `s` can be changed to after using the swaps.

 

Original
C++
 **Example 1:** 

```
Input: s = "dcab", pairs = [[0,3],[1,2]]
Output: "bacd"
Explaination: 
Swap s[0] and s[3], s = "bcad"
Swap s[1] and s[2], s = "bacd"

```

 **Example 2:** 

```
Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
Output: "abcd"
Explaination: 
Swap s[0] and s[3], s = "bcad"
Swap s[0] and s[2], s = "acbd"
Swap s[1] and s[2], s = "abcd"
```

 **Example 3:** 

```
Input: s = "cba", pairs = [[0,1],[1,2]]
Output: "abc"
Explaination: 
Swap s[0] and s[1], s = "bca"
Swap s[1] and s[2], s = "bac"
Swap s[0] and s[1], s = "abc"

```

 

 **Constraints:** 

- 1 <= s.length <= 10^5
- 0 <= pairs.length <= 10^5
- 0 <= pairs[i][0], pairs[i][1] < s.length
- s only contains lower case English letters.

## Solution

**Language:** C++  
**Runtime:** 14 ms (beats 99.71%)  
**Memory:** 53.5 MB (beats 73.56%)  
**Submitted:** 2026-12-02T18:06:30.821Z  

```cpp
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) : parent(n), rank(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;  // lower tree goes under the higher one
        if (rank[x] == rank[y]) rank[x]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);
        for (auto& pair : pairs) dsu.unite(pair[0], pair[1]);

        vector<int> root(n);  // root[i]: the root of i's group
        vector<string> letters(n);  // letters[root]: the letters of its group
        for (int i = 0; i < n; i++) letters[root[i] = dsu.find(i)] += s[i];
        for (auto& chars : letters) ranges::sort(chars, greater{});  // the smallest letter ends on top
        for (int i = 0; i < n; i++) {
            s[i] = letters[root[i]].back();
            letters[root[i]].pop_back();
        }
        return s;
    }
};
```

---

[View on LeetCode](https://leetcode.com/problems/smallest-string-with-swaps/)