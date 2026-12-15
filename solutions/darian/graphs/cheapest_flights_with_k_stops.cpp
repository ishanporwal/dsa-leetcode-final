// 787 (lol): Cheapest flights with k stops

/**
 * n = number of cities (vertices)
 * m = number of flights (edges)
 * k = maximum num stops
 * 
 * Time Complexity: O(k * (n + m)) 
 *  --> The outer loop runs k+1 times. Every time we iterate we copy a verctor 
 *      of size n and iterate through all m flights. 
 * Space Complexity: O(n) 
 *  --> We only store two vectors of size n to keep track of prices. 
 *
 * Steps:
 * 1. Init all prices to infinity
 * 2. Set starting city price to 0
 * 3. Repeat k + 1 times:
 *      - Copy prices into temp vector
 *      - Iterate through each flight
 *          - Skip the unreachable cities
 *          - Update temp price if cheaper path found
 *      - Replace prices with temp vector
 * 4. Return cheapest price (-1 if unreachable)
 */

#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> prices(n, INT_MAX);
        prices[src] = 0;

        for (int i = 0; i < k + 1; i++) {
            vector<int> tmpPrices = prices;
            for (int j = 0; j < flights.size(); j++) {
                int s = flights[j][0];
                int d = flights[j][1];
                int p = flights[j][2];

                if (prices[s] == INT_MAX) {
                    continue;
                }
                if (prices[s] + p < tmpPrices[d]) {
                    tmpPrices[d] = prices[s] + p;
                }
            }
            prices = tmpPrices;
        }
        if (prices[dst] == INT_MAX) {
            return -1;
        }
        return prices[dst];
    }
};