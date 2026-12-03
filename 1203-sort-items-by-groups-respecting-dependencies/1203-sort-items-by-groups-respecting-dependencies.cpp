class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }
        int numGroups = nextGroupId;

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<unordered_set<int>> groupAdjSet(numGroups);
        vector<int> groupIndegree(numGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            int currGroup = group[curr];
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev -> curr
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency: group[prev] -> group[curr]
                int prevGroup = group[prev];
                if (prevGroup != currGroup && groupAdjSet[prevGroup].insert(currGroup).second) {
                    groupIndegree[currGroup]++;
                }
            }
        }

        auto topoSort = [](int totalNodes, const auto& adj, vector<int> indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < totalNodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }
            vector<int> order;
            order.reserve(totalNodes);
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
            if ((int)order.size() != totalNodes) {
                return {};
            }
            return order;
        };

        vector<int> sortedItems = topoSort(n, itemAdj, itemIndegree);
        if (sortedItems.empty()) {
            return {};
        }

        vector<vector<int>> groupAdj(numGroups);
        for (int g = 0; g < numGroups; ++g) {
            groupAdj[g].assign(groupAdjSet[g].begin(), groupAdjSet[g].end());
        }

        vector<int> sortedGroups = topoSort(numGroups, groupAdj, groupIndegree);
        if (sortedGroups.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(numGroups);
        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};