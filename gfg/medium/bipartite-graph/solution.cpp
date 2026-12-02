#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& adj) {
        int n = adj.size();
        // color[i]: -1 = uncolored, 0 = Color A, 1 = Color B
        vector<int> color(n, -1);

        // Handle disconnected components
        for (int start = 0; start < n; ++start) {
            if (color[start] != -1) continue;

            queue<int> q;
            color[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        // Adjacent vertices share the same color (odd cycle found)
                        return false;
                    }
                }
            }
        }

        return true;
    }
};