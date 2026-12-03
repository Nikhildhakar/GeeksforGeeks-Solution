class Solution {
private:
    vector<int> topoSort(int nodes, const vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < nodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(nodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        return static_cast<int>(order.size()) == nodes ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                ++itemIndegree[curr];

                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    ++groupIndegree[group[curr]];
                }
            }
        }

        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupIndegree);
        if (groupOrder.empty()) return {};

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);
        if (itemOrder.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }
        return result;
    }
};