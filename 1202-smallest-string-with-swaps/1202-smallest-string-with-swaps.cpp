class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        vector<int> parent(n);
        vector<int> rank(n, 0);

        // Initially, every index is its own parent
        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Find function
        function<int(int)> find = [&](int x) {
            if(parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        };

        // Union function
        for(auto p : pairs) {
            int x = find(p[0]);
            int y = find(p[1]);

            if(x != y) {
                if(rank[x] < rank[y]) {
                    parent[x] = y;
                }
                else if(rank[x] > rank[y]) {
                    parent[y] = x;
                }
                else {
                    parent[y] = x;
                    rank[x]++;
                }
            }
        }

        // Group characters according to their connected components
        unordered_map<int, vector<char>> groups;

        for(int i = 0; i < n; i++) {
            groups[find(i)].push_back(s[i]);
        }

        // Sort characters in each group
        for(auto &g : groups) {
            sort(g.second.begin(), g.second.end(), greater<char>());
        }

        // Build the smallest lexicographical string
        for(int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;

    }
};