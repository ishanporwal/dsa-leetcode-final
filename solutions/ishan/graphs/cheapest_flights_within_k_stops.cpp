#include <vector>
#include <queue>
#include <limits.h>

class Solution {
public:
    int findCheapestPrice(int n, std::vector<std::vector<int>>& flights, int src, int dst, int k) {
        /*
        can use leveled bfs
        build adj list
        have list for min cost reaching each city
        use queue with city,cost
        go through queue level by level (level = stop) till no stops left
            update min cost list similar to dijkstra's distances
        return min cost at distance or -1

        Space complexity: O(n + m) where m is the length of flights since
        the adjacency list is the biggest, storing n nodes with m elements

        Time complexity: O(n + m * k) where m is the length of flights since
        we go through every flight in the worst case k+1 times
        */
        // adj list -> from : to,price
        std::vector<std::vector<std::pair<int,int>>> adj(n);
        for (const auto& flight : flights) {
            adj[flight[0]].push_back({flight[1],flight[2]});
        }
        // keep track of min costs per city
        std::vector<int> mincost(n,INT_MAX);
        mincost[src]=0;

        // queue for city,cost
        std::queue<std::pair<int,int>> q;
        q.push({src,0});
        int stops = 0;

        while (!q.empty() && stops <= k) {
            int lvl = q.size();
            while (lvl--) {
                auto [city, cost] = q.front();
                q.pop();
                // iterate thru neighbors
                for (const auto& [to, mon] : adj[city]) {
                    if (cost + mon < mincost[to]) {
                        mincost[to] = cost + mon;
                        q.push({to, mincost[to]});
                    }
                }
            }
            stops++;
        }
        if (mincost[dst] == INT_MAX) {
            return -1;
        }
        return mincost[dst];
    }
};
