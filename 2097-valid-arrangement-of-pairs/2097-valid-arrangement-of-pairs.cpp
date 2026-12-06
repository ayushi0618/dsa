class Solution {
    struct CustomHash {
        size_t operator()(uint64_t x) const {
            x += 0x9e3779b97f4a7c15ULL;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            return x ^ (x >> 31);
        }
    };

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = (int)pairs.size();
        unordered_map<int, vector<int>, CustomHash> adj;
        unordered_map<int, int, CustomHash> outDeg, inDeg;

        adj.reserve(n * 2);
        outDeg.reserve(n * 2);
        inDeg.reserve(n * 2);

        for (int i = 0; i < n; i++) {
            int u = pairs[i][0];
            int v = pairs[i][1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int startNode = pairs[0][0];
        for (auto it = outDeg.begin(); it != outDeg.end(); ++it) {
            int node = it->first;
            if (outDeg[node] - inDeg[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<vector<int>> result;
        result.reserve(n);
        dfs(startNode, adj, result);
        reverse(result.begin(), result.end());
        return result;
    }

private:
    void dfs(int u, unordered_map<int, vector<int>, CustomHash>& adj, vector<vector<int>>& result) {
        vector<int>& edges = adj[u];
        while (!edges.empty()) {
            int v = edges.back();
            edges.pop_back();
            dfs(v, adj, result);
            result.push_back({u, v});
        }
    }
};