#include <vector>
#include <queue>
#include <cmath>

class Solution {
public:
    int minCostConnectPoints(std::vector<std::vector<int>>& points) {
        /*
        basically at point we can greedily connect to closest point
        keep track of visited using idxes in list
        use minheap to keep going to closest
        while loop till all connected to
        like dijkstra's at every visit, add dist to get new dist
        unlike dijkstra's go thru every unvisited pt

        Space complexity: O(n^2) where n is number of pts since the min
        heap can have worst case n^2 edges

        Time complexity: O(n^2*log(n)) since there's O(n^2) edges we go through
        in worst case and everything with the heap takes O(log(n))
        */
        int n = points.size();
        // list for visited pts
        std::vector<bool> visited(n, false);

        // min heap -> {dist, pt}
        std::priority_queue<std::pair<int,int>, 
            std::vector<std::pair<int,int>>, 
            std::greater<>> pq;
        pq.push({0,0});

        int cost = 0;
        int connected = 0;

        while (connected < n) {
            auto [dist, pt] = pq.top();
            pq.pop();

            // skip visited
            if (visited[pt]) {
                continue;
            }
            // make connection
            visited[pt] = true;
            cost += dist;
            connected++;

            // go thru all unvisited
            for (int p = 0; p < n; p++) {
                if (!visited[p]) {
                    // calc manhattan dist
                    int newdist = abs(points[pt][0] - points[p][0])
                                 + abs(points[pt][1] - points[p][1]);
                    pq.push({newdist, p});
                }
            }
        }
        return cost;
    }
};
