class Solution {
private:
    bool isSafe(int node, int c, const vector<vector<int>>& adj, const vector<int>& color) {
        for (int nbr : adj[node]) {
            if (color[nbr] == c) {
                return false;
            }
        }
        return true;
    }

    bool solve(int node, int V, int m, const vector<vector<int>>& adj, vector<int>& color) {
        if (node == V) {
            return true;
        }

        for (int c = 1; c <= m; ++c) {
            if (isSafe(node, c, adj, color)) {
                color[node] = c;
                if (solve(node + 1, V, m, adj, color)) {
                    return true;
                }
                color[node] = 0; // Backtrack
            }
        }
        return false;
    }

public:
    bool graphColoring(vector<vector<int>>& adj, int m) {
        int V = static_cast<int>(adj.size());
        vector<int> color(V, 0);
        return solve(0, V, m, adj, color);
    }
};