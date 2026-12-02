#include <vector>
#include <string>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);
        if (rootA != rootB) {
            parent[rootB] = rootA;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // Initialize parent[i] = i

        // 1. Group connected indices
        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // 2. Collect characters belonging to each connected component
        vector<vector<char>> components(n);
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(s[i]);
        }

        // 3. Sort characters in descending order so we can pop the smallest from the back in O(1)
        for (auto& comp : components) {
            sort(comp.rbegin(), comp.rend());
        }

        // 4. Reconstruct the lexicographically smallest string
        for (int i = 0; i < n; ++i) {
            int root = find(i);
            s[i] = components[root].back();
            components[root].pop_back();
        }

        return s;
    }
};