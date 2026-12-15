// 743: Network Delay Time

/**
 * n = number of nodes
 * m = number of edges
 * 
 * Time Complexity: O(n + m log n) 
 *  --> Building the adjacency list takes O(n+m) time and we do O(m) heap 
 *      operations, which each take O(log n) time. 
 * Space Complexity: O(n + m)
 *  --> The adjacency list takes O(n + m) space, the min heap takes O(m), and 
 *      the visited vector takes O(n)
 *
 * Steps:
 * 1. Create adjacency list to store neighbors and edges weights
 * 2. Initialize min heap 
 * 3. While heap is not empty:
 *      - Remove node with smallest total time
 *      - Skip if already visited
 *      - Mark node as visited and update max time
 *      - Add unvisited neighbors and their times
 * 4. If all nodes were visited, return max time
 * 5. Otherwise, return -1
 */

#include <vector>
#include <queue>
#include <functional>
#include <utility>
#include <algorithm>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> edges(n + 1);

        for (int i = 0; i < times.size(); i++) {
            int u = times[i][0];
            int v = times[i][1];
            int w = times[i][2];

            edges[u].push_back({v, w});
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, k});

        vector<bool> visit(n + 1, false);
        int count = 0;
        int t = 0;

        while (!minHeap.empty()) {
            int w1 = minHeap.top().first;
            int n1 = minHeap.top().second;
            minHeap.pop();

            if (visit[n1]) {
                continue;
            }
            visit[n1] = true;
            count++;
            t = max(t, w1);

            for (int i = 0; i < edges[n1].size(); i++) {
                int n2 = edges[n1][i].first;
                int w2 = edges[n1][i].second;
                if (!visit[n2]) {
                    minHeap.push({w1 + w2, n2});
                }
            }
        }
        if (count == n) {
            return t;
        }
        return -1;
    }
};
