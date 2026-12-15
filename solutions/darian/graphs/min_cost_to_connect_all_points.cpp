// 1584. Min Cost to Connect All Points

/**
 * n = number of points
 * 
 * Time Complexity: O(n^2 log n) 
 *  --> We build the adjacency list in O(n^2) time, and we perform up to O(n^2)
 *      heap operations, which each take O(logn) time
 * Space Complexity: O(n^2)
 *  --> The adjacency list and the min heap can each store up to O(n^2) entries.
 *      The visited vector takes O(n) space.
 *
 * Steps:
 * 1. Calculate Manhattan distance between every pair of points
 * 2. Store edges and distances in adjacency list
 * 3. Initialize min heap with starting node and cost 0
 * 4. While not all nodes are visited:
 *      - Remove edge with smallest cost
 *      - Skip if node was already visited
 *      - Add cost to total and mark the node as visited
 *      - Add unvisited neighbors to min heap
 * 5. Return total minimum cost
 */

#include <vector>
#include <queue>
#include <functional>
#include <utility>
#include <cstdlib>
using namespace std;

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<pair<int, int>>> adj(n);

        // Build adjacency list
        for (int i = 0; i < n; i++) {
            int x1 = points[i][0];
            int y1 = points[i][1];

            for (int j = i + 1; j < n; j++) {
                int x2 = points[j][0];
                int y2 = points[j][1];

                int dist = abs(x1 - x2) + abs(y1 - y2);

                adj[i].push_back({dist, j});
                adj[j].push_back({dist, i});
            }
        }

        // Prim's algorithm
        int res = 0;
        int count = 0;
        vector<bool> visit(n, false);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, 0});

        while (count < n) {
            int cost = minHeap.top().first;
            int i = minHeap.top().second;
            minHeap.pop();

            if (visit[i]) {
                continue;
            }
            res = res + cost;
            visit[i] = true;
            count++;

            for (int j = 0; j < adj[i].size(); j++) {
                int neiCost = adj[i][j].first;
                int nei = adj[i][j].second;
                if (!visit[nei]) {
                    minHeap.push({neiCost, nei});
                }
            }
        }

        return res;
    }
};