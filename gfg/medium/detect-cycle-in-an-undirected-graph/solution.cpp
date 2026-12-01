class Solution {
private:
    bool dfs(int node, int parent, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (dfs(neighbor, node, adj, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor that is not our direct parent means a cycle exists
                return true;
            }
        }

        return false;
    }

public:
    bool isCycle(vector<vector<int>>& adj) {
        int v = adj.size();
        vector<bool> visited(v, false);

        for (int i = 0; i < v; ++i) {
            if (!visited[i]) {
                if (dfs(i, -1, adj, visited)) {
                    return true;
                }
            }
        }

        return false;
    }
};