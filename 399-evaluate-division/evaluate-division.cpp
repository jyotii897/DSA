
class Solution {
public:
    double dfs(int qnode1, int qnode2,
               vector<vector<pair<int, double>>>& adj_lst,
               vector<int>& visited) {
        visited[qnode1] = 1;
        double res = 1.0;

        for (auto &iter : adj_lst[qnode1]) {
            int nn = iter.first;
            double wt = iter.second;

            // If direct neighbor is the target, just return the edge weight
            if (nn == qnode2) {
                return res * wt;
            }

            // Otherwise try deeper DFS if not visited
            if (!visited[nn]) {
                double div = dfs(nn, qnode2, adj_lst, visited);
                if (div != -1.0) {
                    // Found a path: qnode1 -> ... -> qnode2
                    res = res * div * wt;
                    return res;
                }
            }
        }
        return -1.0;  // No path found
    }

    vector<double> calcEquation(vector<vector<string>>& equations,
                                vector<double>& values,
                                vector<vector<string>>& queries) {
        vector<double> ans;
        unordered_map<string, int> mp;
        int idx = 0;

        // Assign an index to each variable
        for (int i = 0; i < (int)equations.size(); i++) {
            const string &a = equations[i][0];
            const string &b = equations[i][1];

            if (!mp.count(a)) mp[a] = idx++;
            if (!mp.count(b)) mp[b] = idx++;
        }

        // Build adjacency list
        vector<vector<pair<int, double>>> adj_lst(idx);
        for (int i = 0; i < (int)equations.size(); i++) {
            int u = mp[equations[i][0]];
            int v = mp[equations[i][1]];
            double val = values[i];

            adj_lst[u].push_back({v, val});       // u / v = val
            adj_lst[v].push_back({u, 1.0 / val}); // v / u = 1/val
        }

        // Process queries
        for (int i = 0; i < (int)queries.size(); i++) {
            const string &s = queries[i][0];
            const string &t = queries[i][1];

            // If variable missing, answer is -1.0
            if (!mp.count(s) || !mp.count(t)) {
                ans.push_back(-1.0);
                continue;
            }

            int node1 = mp[s];
            int node2 = mp[t];

            if (node1 == node2) {
                ans.push_back(1.0);
                continue;
            }

            vector<int> visited(idx, 0);
            double res = dfs(node1, node2, adj_lst, visited);
            ans.push_back(res);
        }

        return ans;
    }
};