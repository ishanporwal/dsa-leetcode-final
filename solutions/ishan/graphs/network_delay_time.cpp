#include <vector>
#include <queue>
#include <limits.h>

class Solution {
public:
    int networkDelayTime(std::vector<std::vector<int>>& times, int n, int k) {
        /*
        this is just dijkstra's
        create adjacency list where u -> pairs v1-w1,v2-w2
        have list for shortest dist from k to node
        bfs with min heap of pair<dist from k to node, node>

        Space complexity: O(n + m) where n is the number of nodes and m
        is the length of times since the adjacency list is the biggest,
        storing n nodes with m elements

        Time complexity: O(n + m * log(m)) where n is the number of nodes and m
        is the length of times since we're going through every edge in the worst
        case and everything with the heap takes log(m)
        */

        // adj list
        std::vector<std::vector<std::pair<int,int>>> adj(n + 1);
        for (const auto& time : times) {
            adj[time[0]].push_back({time[1],time[2]});
        }

        // closest distances to each node from k init inf
        // doesn't matter than node 0 unused
        std::vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        // min heap sorted by shortest distance
        std::priority_queue<std::pair<int,int>, 
            std::vector<std::pair<int,int>>, 
            std::greater<>> pq;
        
        pq.push({0,k});

        while (!pq.empty()) {
            auto [d,u] = pq.top();
            pq.pop();
            // skip larger dist
            if (d > dist[u]) {
                continue;
            }
            // go thru neighbors
            for (const auto& [v,w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        // find longest post algo
        int max = 0;
        for (int i = 1; i<=n; i++) {
            // impos to reach all nodes
            if (dist[i] == INT_MAX) {
                return -1;
            }
            max = std::max(max, dist[i]);
        }
        return max;
    }
};
