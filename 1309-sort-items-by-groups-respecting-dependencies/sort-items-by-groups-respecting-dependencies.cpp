
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int nei : adj[node]) {
                indegree[nei]--;

                if (indegree[nei] == 0) {
                    q.push(nei);
                }
            }
        }

        if (order.size() != adj.size()) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Create two graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[i] == group[prev]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort both graphs
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // Collect items group-wise
        vector<vector<int>> itemsInGroup(m);

        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
